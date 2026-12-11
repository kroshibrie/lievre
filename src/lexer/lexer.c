#include "lexer/lexer.h"
#include "alias.h"
#include "sds.h"
#include "log.h"
#include <stdio.h>
#include <ctype.h>

bool is_num (char c) {
  return (c >= '0' && c <= '9');
}

bool is_alpha (char c) {
  return (c >= 'a' && c <= 'Z')
    || (c >= 'A' && c <= 'Z')
    || (c == '_');
}

bool is_alphanum (char c) {
  return is_num(c) || is_alpha(c);
}

bool is_whitespace (char c) {
  return c == ' '
    || c == '\t'
    || c == '\r'
    || c == '\n';
}

struct lexer new_lexer (string src) {
  log_info("created lexer");
  return (struct lexer){
    src,
    0, 0,
    1, 1
  };
}

bool lexer_is_at_end (struct lexer* lexer) {
  return lexer->current >= sdslen(lexer->src);
}

char lexer_peek (struct lexer* lexer) {
  if (lexer_is_at_end(lexer)) return '\0';
  return lexer->src[lexer->current];
}

char lexer_advance (struct lexer* lexer) {
  if (lexer_is_at_end(lexer)) return '\0';
  lexer->current++;
  return lexer->src[lexer->current - 1];
}

void lexer_skip_whitespace (struct lexer* lexer) {
  while (!lexer_is_at_end(lexer) && is_whitespace(lexer_peek(lexer))) lexer_advance(lexer);
}

void lexer_skip_comments (struct lexer* lexer) {
  if (!lexer_is_at_end(lexer) && lexer_peek(lexer) == '/') {
    while (!lexer_is_at_end(lexer) && lexer_peek(lexer) != '\n') lexer_advance(lexer);
  }
  lexer_advance(lexer);
}

struct token lexer_lex_string (struct lexer* lexer) {
  while (!lexer_is_at_end(lexer) && lexer_peek(lexer) != '"') {
    if (lexer_peek(lexer) == '\\') lexer_advance(lexer);
    lexer_advance(lexer);
  }
  lexer_advance(lexer);
  return lexer_emit(lexer, TT_String);
}

struct token lexer_lex_number (struct lexer* lexer) {
  bool i = true; // integer?
  bool d = true; // (if not int) double?
  while (!lexer_is_at_end(lexer) && is_num(lexer_peek(lexer))) lexer_advance(lexer);
  if (lexer_peek(lexer) == '.') {
    i = false; // dot found so can no longer be integer
    lexer_advance(lexer);
    while (!lexer_is_at_end(lexer) && is_num(lexer_peek(lexer))) lexer_advance(lexer);
    if (lexer_peek(lexer) == 'f') {
      lexer_advance(lexer);
      d = false; // can no longer be double
    }
  }

  if (i) return lexer_emit(lexer, TT_Integer);
  if (d) return lexer_emit(lexer, TT_Double);
  return lexer_emit(lexer, TT_Float);
}

#define EMIT_KEYWORD(text, type) if (CHS_EQ(lexer_get_substr(lexer), text)) return lexer_emit(lexer, type)

struct token lexer_lex_symbol (struct lexer* lexer) {
  while (!lexer_is_at_end(lexer) && ((bool)isalnum((int)lexer_peek(lexer)) || lexer_peek(lexer) == '_')) lexer_advance(lexer);
  if (CHS_EQ(lexer_get_substr(lexer), "true")) return lexer_emit(lexer, TT_True);
  if (CHS_EQ(lexer_get_substr(lexer), "false")) return lexer_emit(lexer, TT_False);
  if (CHS_EQ(lexer_get_substr(lexer), "NULL")) return lexer_emit(lexer, TT_Null);

  EMIT_KEYWORD("struct", TT_KW_Struct);
  EMIT_KEYWORD("enum", TT_KW_Enum);
  EMIT_KEYWORD("if", TT_KW_If);
  EMIT_KEYWORD("unless", TT_KW_Unless);
  EMIT_KEYWORD("elif", TT_KW_Elif);
  EMIT_KEYWORD("else", TT_KW_Else);
  EMIT_KEYWORD("while", TT_KW_While);
  EMIT_KEYWORD("until", TT_KW_Until);
  EMIT_KEYWORD("do", TT_KW_Do);
  EMIT_KEYWORD("return", TT_KW_Return);
  EMIT_KEYWORD("break", TT_KW_Break);
  EMIT_KEYWORD("continue", TT_KW_Continue);

  return lexer_emit(lexer, TT_Symbol);
}

struct token lexer_lex_char (struct lexer* lexer) {
  char y = lexer_advance(lexer);
  if (y == '\\') lexer_advance(lexer);
  lexer_advance(lexer);
  return lexer_emit(lexer, TT_Char);
}

string lexer_get_substr (struct lexer* lexer) {
  string tmp = sdsdup(lexer->src);
  sdsrange(tmp, lexer->start, lexer->current - 1);
  return tmp;
}

struct span lexer_get_span (struct lexer* lexer) {
  char* ptr = lexer->src + (usize)lexer->start;
  return (struct span) {
    ptr,
    lexer->current - lexer->start
  };
}

struct token lexer_emit (struct lexer* lexer, enum token_type token_type) {
  if (token_type == TT_EOF) {
    return new_token (TT_EOF, (struct span){NULL, 0}, lexer->ln, lexer->ch);
  }

  return new_token (token_type, lexer_get_span(lexer), lexer->ln, lexer->ch);
}

struct token lexer_next (struct lexer* lexer) {
  lexer_skip_whitespace(lexer);
  if (lexer_is_at_end(lexer)) {
    if (lexer->src) {
      log_info("lexer reached end of file, removing source pointer");
      lexer->src = NULL;
    }
    return lexer_emit(lexer, TT_EOF);
  };

  lexer->start = lexer->current;

  char c = lexer_advance(lexer);

  if (c == '+') return lexer_emit(lexer, TT_Plus);
  if (c == '-') return lexer_emit(lexer, TT_Dash);
  if (c == '*') return lexer_emit(lexer, TT_Star);
  if (c == '/') {
    if (lexer_peek(lexer) == '/') {
      lexer_skip_comments(lexer);
    } else {
      return lexer_emit(lexer, TT_Slash);
    }
  }

  if (c == '(') return lexer_emit(lexer, TT_LParen);
  if (c == ')') return lexer_emit(lexer, TT_RParen);

  if (c == '[') return lexer_emit(lexer, TT_LBracket);
  if (c == ']') return lexer_emit(lexer, TT_RBracket);

  if (c == '{') return lexer_emit(lexer, TT_LBrace);
  if (c == '}') return lexer_emit(lexer, TT_RBrace);

  if (c == ';') return lexer_emit(lexer, TT_Semicolon);
  if (c == '=') return lexer_emit(lexer, TT_Equals);

  if (c == '<') return lexer_emit(lexer, TT_Lesser);
  if (c == '>') return lexer_emit(lexer, TT_Greater);
  if (c == ',') return lexer_emit(lexer, TT_Comma);

  if (c == '"') return lexer_lex_string(lexer);
  if (c == '\'') return lexer_lex_char(lexer);
  if (is_num(c)) return lexer_lex_number(lexer);
  if ((bool)isalpha((int)c)) return lexer_lex_symbol(lexer);

  log_info("reached lexer end with character '%i' '%c'", (int)c, c);
  log_todo("turn this into an error (invalid token)");

  // placeholder while there's still token types
  // i havent added since i have yet to finalize
  // the syntactic implementation of liev
  //                   vvvv
  return lexer_emit(lexer, TT_EOF);
}
