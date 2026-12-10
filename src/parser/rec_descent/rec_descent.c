#pragma once
#include "parser/rec_descent/rec_descent.h"
#include "parser/ast.h"
#include "log.h"
#include "lexer/token.h"
#include "stb_ds.h"
#include "parser/scope.h"
#include "parser/parser.h"

struct rec_descent* rec_descent_new (string src) {
  struct rec_descent* ptr = malloc(sizeof(struct rec_descent));
  ptr->base = new_parser_base(src, rec_descent_parse, rec_descent_free);
  return ptr;
}

struct ast* rec_descent_parse (struct parser* parser) {
  log_info("rec_descent_parse");
  struct rec_descent* rd_parser = (struct rec_descent*)parser;

  return rdp_program(rd_parser);
}

void rec_descent_free (struct parser* parser) {
  log_todo("free recursive descent parser");
}

struct token rd_next (struct rec_descent* parser) {
  struct parser* ptr = (struct parser*) parser;
  return parser_next(ptr);
}

struct token rd_expect (struct rec_descent* parser, enum token_type token_type) {
  struct parser* ptr = (struct parser*) parser;
  return parser_expect(ptr, token_type);
}

struct token* rd_peek (struct rec_descent* parser, usize amt) {
  struct parser* ptr = (struct parser*) parser;
  return parser_peek(ptr, amt);
}

bool rd_is_next(struct rec_descent* parser, usize amt, enum token_type token_type) {
  struct parser* ptr = (struct parser*) parser;
  return parser_is_next(ptr, amt, token_type);
}

struct parser* rd_cast (struct rec_descent* parser) {
  return (struct parser*) parser;
}

struct ast* rdp_program (struct rec_descent* parser) {
  return rdp_toplevel(parser);
}

struct ast* rdp_toplevel (struct rec_descent* parser) {
  return rdp_func_decl(parser);
}

struct ast* rdp_parameter (struct rec_descent* parser) {
  struct ast* type = rdp_type(parser);
  struct token symbol = rd_expect(parser, TT_Symbol);

  log_info("adding parameter symbol");
  span_print("(this one)", &(symbol.span));
  struct symbol param_symbol = symbol_new(symbol.span, ST_VARIABLE, SS_PARAMETER, type);
  scope_insert(rd_cast(parser)->current_scope, param_symbol);
  return AST_NEW(AST_PARAMETER, type, symbol);
}

struct ast* rdp_param_list (struct rec_descent* parser) {
  struct ast** list = NULL;
  if (rd_is_next(parser, 0, TT_Type)) {
    arrput(list, rdp_parameter(parser));

    while (rd_is_next(parser, 0, TT_Comma)) {
      rd_expect(parser, TT_Comma);
      arrput(list, rdp_parameter(parser));
    }
  }

  return AST_NEW(AST_PARAM_LIST, list);
}

struct ast* rdp_func_sign (struct rec_descent* parser) {
  struct ast* return_type = rdp_type(parser);
  struct token symbol = rd_expect(parser, TT_Symbol);

  log_info("adding function symbol");
  span_print("(this one)", &(symbol.span));
  struct symbol func_symbol = symbol_new(symbol.span, ST_FUNCTION, SS_GLOBAL, return_type);
  scope_insert(rd_cast(parser)->global_scope, func_symbol);

  rd_expect(parser, TT_LParen);
  struct ast* param_list = rdp_param_list(parser);
  rd_expect(parser, TT_RParen);

  return AST_NEW(AST_FUNC_SIGN, return_type, symbol, param_list);
}

struct ast* rdp_func_decl (struct rec_descent* parser) {
  struct ast* signature = rdp_func_sign(parser);
  struct ast* block = rdp_block(parser);
  return AST_NEW(AST_FUNC_DECL, signature, block);
}

struct ast* rdp_block (struct rec_descent* parser) {
  rd_expect(parser, TT_LBrace);
  rd_expect(parser, TT_RBrace);
  return AST_NEW(AST_BLOCK, NULL);
}

// ...

struct ast* rdp_type (struct rec_descent* parser) {
  struct ast* type = AST_NEW(AST_TYPE, rd_expect(parser, TT_Type));

  while (rd_is_next(parser, 0, TT_Star)) {
    rd_expect(parser, TT_Star);
    type = AST_NEW(AST_POINTER_TYPE, type);
  }

  return type;
}
