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
  log_info("rdp_program");
  return rdp_toplevel(parser);
}

struct ast* rdp_toplevel (struct rec_descent* parser) {
  log_info("rdp_toplevel");
  return rdp_func_decl(parser);
}

struct ast* rdp_parameter (struct rec_descent* parser) {
  log_info("rdp_parameter");
  struct ast* type = rdp_type(parser);
  struct token symbol = rd_expect(parser, TT_Symbol);

  parser_add_local_symbol(rd_cast(parser), &symbol, ST_VARIABLE, SS_PARAMETER, type);
  return AST_NEW(AST_PARAMETER, type, symbol);
}

struct ast* rdp_param_list (struct rec_descent* parser) {
  log_info("rdp_param_list");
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
  log_info("rdp_func_sign");
  struct ast* return_type = rdp_type(parser);
  struct token symbol = rd_expect(parser, TT_Symbol);

  parser_add_global_symbol(rd_cast(parser), &symbol, ST_FUNCTION, SS_GLOBAL, return_type);

  rd_expect(parser, TT_LParen);
  struct ast* param_list = rdp_param_list(parser);
  rd_expect(parser, TT_RParen);

  return AST_NEW(AST_FUNC_SIGN, return_type, symbol, param_list);
}

struct ast* rdp_func_decl (struct rec_descent* parser) {
  log_info("rdp_func_decl");
  struct ast* signature = rdp_func_sign(parser);
  struct ast* block = rdp_block(parser);
  return AST_NEW(AST_FUNC_DECL, signature, block);
}

struct ast* rdp_block (struct rec_descent* parser) {
  log_info("rdp_block");
  rd_expect(parser, TT_LBrace);
  rd_expect(parser, TT_RBrace);
  return AST_NEW(AST_BLOCK, NULL);
}

struct ast* rdp_struct_field (struct rec_descent* parser) {
  log_info("rdp_struct_field");
  struct ast* type = rdp_type(parser);
  struct token symbol = rd_expect(parser, TT_Symbol);
  rd_expect(parser, TT_Semicolon);

  return AST_NEW(AST_STRUCT_FIELD, type, symbol);
}

struct ast* rdp_struct_decl (struct rec_descent* parser) {
  log_info("rdp_struct_decl");
  rd_expect(parser, TT_KW_Struct);
  struct token symbol = rd_expect(parser, TT_Symbol);
  parser_add_global_symbol(rd_cast(parser), &symbol, ST_STRUCT, SS_GLOBAL, NULL);
  struct ast** fields = NULL;
  rd_expect(parser, TT_LBrace);
  if (!rd_is_next(parser, 0, TT_Type)) {
    log_todo("add warning for cannot support empty structs");
  } else {
    while (rd_is_next(parser, 0, TT_Type)) {
      arrput(fields, rdp_struct_field(parser));
    }
  }
  rd_expect(parser, TT_RBrace);

  return AST_NEW(AST_STRUCT_DECL, symbol, fields);
}

struct ast* rdp_enum_decl (struct rec_descent* parser) {
  log_info("rdp_enum_decl");
  rd_expect(parser, TT_KW_Enum);
  struct token symbol = rd_expect(parser, TT_Symbol);
  parser_add_global_symbol(rd_cast(parser), &symbol, ST_ENUM, SS_GLOBAL, NULL);
  rd_expect(parser, TT_LBrace);
  struct token* variants = NULL;
  if (!rd_is_next(parser, 0, TT_Symbol)) {
    log_todo("add warning for cannot support empty enums");
  } else {
    arrput(variants, rd_expect(parser, TT_Symbol));
    while (rd_is_next(parser, 0, TT_Comma)) {
      rd_expect(parser, TT_Comma);
      arrput(variants, rd_expect(parser, TT_Symbol));
    }
  }
  return AST_NEW(AST_ENUM_DECL, symbol, variants);
}

// ...

struct ast* rdp_type (struct rec_descent* parser) {
  log_info("rdp_type");
  struct ast* type = AST_NEW(AST_TYPE, rd_expect(parser, TT_Type));

  while (rd_is_next(parser, 0, TT_Star)) {
    rd_expect(parser, TT_Star);
    type = AST_NEW(AST_POINTER_TYPE, type);
  }

  return type;
}
