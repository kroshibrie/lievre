#pragma once
#include "parser/ast.h"
#include "lexer/token.h"
#include "lexer/lexer.h"
#include "alias.h"
#include <stdbool.h>

struct parser {
  string src;

  struct ast* (*parse) (struct parser* parser);
  void (*free) (struct parser* parser);

  struct lexer lexer;

  struct token* hold; // stb_ds array

  struct scope* global_scope;
  struct scope* current_scope;
};

struct parser new_parser_base (string src, struct ast* (*parse) (struct parser* parser), void (*free) (struct parser* parser));

struct token parser_transform_token (struct parser* parser, struct token token);
void parser_ensure_holding (struct parser* parser, usize size);

struct token parser_next (struct parser* parser);
struct token parser_expect (struct parser* parser, enum token_type token_type);
struct token* parser_peek (struct parser* parser, usize amt);
bool parser_is_next (struct parser* parser, usize amt, enum token_type token_type);

void parser_add_global_symbol (struct parser* parser, struct token* token, enum symbol_type type, enum symbol_scope scope, struct ast* val_type);
