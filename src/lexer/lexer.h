#pragma once

// lexer.h :
//
// tokenizer (lexer) implementation

#include <stdbool.h>

#include "alias.h"
#include "token.h"

bool is_num (char c);
bool is_alpha (char c);
bool is_alphanum (char c);
bool is_whitespace (char c);

struct lexer {
  string src;

  u32 start, current;

  u32 ln, ch;
};

struct lexer new_lexer (string src);

bool lexer_is_at_end (struct lexer* lexer);

char lexer_peek (struct lexer* lexer);
char lexer_advance (struct lexer* lexer);

void lexer_skip_whitespace (struct lexer* lexer);
void lexer_skip_comments (struct lexer* lexer);

struct token lexer_lex_string (struct lexer* lexer);
struct token lexer_lex_number (struct lexer* lexer);
struct token lexer_lex_symbol (struct lexer* lexer);
struct token lexer_lex_char (struct lexer* lexer);

struct lexer_substring {
  char* span;
  usize length;
};

string lexer_get_span_as_alloc (struct lexer* lexer);
struct lexer_substring lexer_get_substr (struct lexer* lexer);

struct token lexer_emit (struct lexer* lexer, enum token_type token_type);
struct token lexer_next (struct lexer* lexer);
