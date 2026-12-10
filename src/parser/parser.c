#include "parser/scope.h"
#include "parser/parser.h"
#include "parser/ast.h"
#include "lexer/token.h"
#include "alias.h"
#include "stb_ds.h"
#include "log.h"
#include <stdbool.h>

struct parser new_parser_base (string src, struct ast* (*parse) (struct parser* parser), void (*free) (struct parser* parser)) {
  struct scope* global = scope_new();
  return (struct parser) {
    src,
    parse,
    free,
    new_lexer(src),
    NULL,
    global,
    global
  };
}

struct token parser_transform_token (struct parser* parser, struct token token) {
  if (token.token_type != TT_Symbol && token.token_type != TT_Type) return token;
  bool is_type = scope_is_type(parser->global_scope, &token);
  token.token_type = is_type ? TT_Type : TT_Symbol;
  return token;
}

void parser_ensure_holding (struct parser* parser, usize size) {
  while (arrlenu(parser->hold) < size) {
    arrput(parser->hold, lexer_next(&(parser->lexer)));
  }
}

struct token parser_next (struct parser* parser) {
  parser_ensure_holding(parser, 1);
  struct token tmp = parser->hold[0];
  arrdel(parser->hold, 0);
  tmp = parser_transform_token(parser, tmp);
  return tmp;
}

struct token parser_expect (struct parser* parser, enum token_type token_type) {
  struct token next = parser_next(parser);
  log_debug("expect ( %s )", get_token_type_name(token_type));
  if (next.token_type != token_type) {
    log_todo("turn into parser expected diff token error");
  }
  return next;
}

struct token* parser_peek (struct parser* parser, usize amt) {
  parser_ensure_holding(parser, amt+1);
  parser->hold[amt] = parser_transform_token(parser, parser->hold[amt]);
  return &(parser->hold[amt]);
}

bool parser_is_next (struct parser* parser, usize amt, enum token_type token_type) {
  struct token* peek = parser_peek(parser, amt);
  bool was_it = peek->token_type == token_type;
  return was_it;
}

void parser_add_global_symbol (struct parser* parser, struct token* token, enum symbol_type type, enum symbol_scope scope, struct ast* val_type) {
  struct symbol symbol = symbol_new(token->span, type, scope, val_type);
  scope_insert(parser->global_scope, symbol);
}

void parser_add_local_symbol (struct parser* parser, struct token* token, enum symbol_type type, enum symbol_scope scope, struct ast* val_type) {
  struct symbol symbol = symbol_new(token->span, type, scope, val_type);
  scope_insert(parser->current_scope, symbol);
}
