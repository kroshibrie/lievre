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

void rd_push_scope (struct rec_descent* parser) {
  struct parser* ptr = (struct parser*) parser;
  parser_push_scope(ptr);
}

void rd_pop_scope (struct rec_descent* parser) {
  struct parser* ptr = (struct parser*) parser;
  parser_pop_scope(ptr);
}

struct parser* rd_cast (struct rec_descent* parser) {
  return (struct parser*) parser;
}

struct ast* rdp_program (struct rec_descent* parser) {
  log_info("rdp_program");
  struct ast** toplevels = NULL;
  while (!rd_is_next(parser, 0, TT_EOF)) {
    arrput(toplevels, rdp_toplevel(parser));
  }
  return AST_NEW(AST_PROGRAM, toplevels);
}

struct ast* rdp_toplevel (struct rec_descent* parser) {
  log_info("rdp_toplevel");
  if (rd_is_next(parser, 0, TT_Type)) return rdp_func_decl(parser);
  if (rd_is_next(parser, 0, TT_KW_Struct)) return rdp_struct_decl(parser);
  if (rd_is_next(parser, 0, TT_KW_Enum)) return rdp_enum_decl(parser);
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

struct ast* rdp_null_stmt (struct rec_descent* parser) {
  log_info("rdp_null_stmt");
  rd_expect(parser, TT_Semicolon);
  return AST_NEW_EMPTY(AST_NULL_STMT);
}

struct ast* rdp_return_stmt (struct rec_descent* parser) {
  log_info("rdp_return_stmt");
  rd_expect(parser, TT_KW_Return);
  // TODO: optionally parse expression
  rd_expect(parser, TT_Semicolon);
  return AST_NEW_EMPTY(AST_RETURN_STMT); // change when expression parsed
}

struct ast* rdp_continue_stmt (struct rec_descent* parser) {
  log_info("rdp_continue_stmt");
  rd_expect(parser, TT_KW_Continue);
  rd_expect(parser, TT_Semicolon);
  return AST_NEW_EMPTY(AST_CONTINUE_STMT);
}

struct ast* rdp_break_stmt (struct rec_descent* parser) {
  log_info("rdp_break_stmt");
  rd_expect(parser, TT_KW_Break);
  rd_expect(parser, TT_Semicolon);
  return AST_NEW_EMPTY(AST_BREAK_STMT);
}

struct ast* rdp_if_stmt (struct rec_descent* parser) {
  log_info("rdp_if_stmt");
  rd_expect(parser, TT_KW_If);
  rd_expect(parser, TT_LParen);

  struct ast* expression = rdp_expression(parser);

  rd_expect(parser, TT_RParen);

  struct ast* block = rdp_block(parser);

  struct ast** elif_clauses = NULL;
  struct ast* else_clause = NULL;

  while (rd_is_next(parser, 0, TT_KW_Elif)) {
    arrput(elif_clauses, rdp_elif_clause(parser));
  }

  if (rd_is_next(parser, 0, TT_KW_Else)) {
    else_clause = rdp_else_clause(parser);
  }

  return AST_NEW(AST_IF_STMT, expression, block, elif_clauses, else_clause);
}

struct ast* rdp_unless_stmt (struct rec_descent* parser) {
  log_info("rdp_unless_stmt");
  rd_expect(parser, TT_KW_Unless);
  rd_expect(parser, TT_LParen);

  struct ast* expression = rdp_expression(parser);

  rd_expect(parser, TT_RParen);

  struct ast* block = rdp_block(parser);

  struct ast** elif_clauses = NULL;
  struct ast* else_clause = NULL;

  while (rd_is_next(parser, 0, TT_KW_Elif)) {
    arrput(elif_clauses, rdp_elif_clause(parser));
  }

  if (rd_is_next(parser, 0, TT_KW_Else)) {
    else_clause = rdp_else_clause(parser);
  }

  return AST_NEW(AST_UNLESS_STMT, expression, block, elif_clauses, else_clause);
}

struct ast* rdp_elif_clause (struct rec_descent* parser) {
  log_info("rdp_elif_clause");
  rd_expect(parser, TT_KW_Elif);
  rd_expect(parser, TT_LParen);

  struct ast* expression = rdp_expression(parser);

  rd_expect(parser, TT_RParen);

  struct ast* block = rdp_block(parser);

  return AST_NEW(AST_ELIF_CLAUSE, expression, block);
}

struct ast* rdp_else_clause (struct rec_descent* parser) {
  log_info("rdp_else_clause");
  rd_expect(parser, TT_KW_Else);

  struct ast* block = rdp_block(parser);

  return AST_NEW(AST_ELSE_CLAUSE, block);
}

struct ast* rdp_while_stmt (struct rec_descent* parser) {
  log_info("rdp_while_stmt");

}

struct ast* rdp_until_stmt (struct rec_descent* parser) {
  log_info("rdp_until_stmt");

}

struct ast* rdp_do_while_stmt (struct rec_descent* parser) {
  log_info("rdp_do_while_stmt");

}

struct ast* rdp_do_until_stmt (struct rec_descent* parser) {
  log_info("rdp_do_until_stmt");

}

struct ast* rdp_expr_stmt (struct rec_descent* parser) {
  log_info("rdp_expr_stmt");

  struct ast* expr = rdp_expression(parser);
  rd_expect(parser, TT_Semicolon);

  return AST_NEW(AST_EXPR_STMT, expr);
}

struct ast* rdp_block (struct rec_descent* parser) {
  log_info("rdp_block");
  struct ast** statements = NULL;
  rd_expect(parser, TT_LBrace);
  rd_push_scope(parser);
  while (!rd_is_next(parser, 0, TT_RBrace)) {
    arrput(statements, rdp_statement(parser));
  }
  rd_pop_scope(parser);
  rd_expect(parser, TT_RBrace);
  return AST_NEW(AST_BLOCK, statements);
}

struct ast* rdp_statement (struct rec_descent* parser) {
  log_info("rdp_statement");

  if (rd_is_next(parser, 0, TT_LBrace)) return rdp_block(parser);
  if (rd_is_next(parser, 0, TT_KW_If)) return rdp_if_stmt(parser);
  if (rd_is_next(parser, 0, TT_KW_Unless)) return rdp_unless_stmt(parser);

  return rdp_expr_stmt(parser);
}

struct ast* rdp_expression (struct rec_descent* parser) {
  log_info("rdp_expression");
  return rdp_inplace(parser);
}

struct ast* rdp_inplace (struct rec_descent* parser) {
  log_info("rdp_inplace");
  struct ast* expr = rdp_ternary(parser);

  return expr;
}

struct ast* rdp_ternary (struct rec_descent* parser) {
  log_info("rdp_ternary");
  struct ast* expr = rdp_logical_or(parser);

  return expr;
}

struct ast* rdp_logical_or (struct rec_descent* parser) {
  log_info("rdp_logical_or");
  struct ast* expr = rdp_logical_and(parser);

  return expr;
}

struct ast* rdp_logical_and (struct rec_descent* parser) {
  log_info("rdp_logical_and");
  struct ast* expr = rdp_bitwise_or(parser);

  return expr;
}

struct ast* rdp_bitwise_or (struct rec_descent* parser) {
  log_info("rdp_bitwise_or");
  struct ast* expr = rdp_bitwise_xor(parser);

  return expr;
}

struct ast* rdp_bitwise_xor (struct rec_descent* parser) {
  log_info("rdp_bitwise_xor");
  struct ast* expr = rdp_bitwise_and(parser);

  return expr;
}

struct ast* rdp_bitwise_and (struct rec_descent* parser) {
  log_info("rdp_bitwise_and");
  struct ast* expr = rdp_equality(parser);

  return expr;
}

struct ast* rdp_equality (struct rec_descent* parser) {
  log_info("rdp_equality");
  struct ast* expr = rdp_comparison(parser);

  return expr;
}

struct ast* rdp_comparison (struct rec_descent* parser) {
  log_info("rdp_comparison");
  struct ast* expr = rdp_bitwise_shift(parser);

  return expr;
}

struct ast* rdp_bitwise_shift (struct rec_descent* parser) {
  log_info("rdp_bitwise_shift");
  struct ast* expr = rdp_term(parser);

  return expr;
}

struct ast* rdp_term (struct rec_descent* parser) {
  log_info("rdp_term");
  struct ast* expr = rdp_factor(parser);

  while (rd_is_next(parser, 0, TT_Plus)
      || rd_is_next(parser, 0, TT_Dash)) {
    struct token op = rd_next(parser);
    struct ast* right = rdp_factor(parser);
    expr = AST_NEW(AST_BINARY_OP, expr, op, right);
  }

  return expr;
}

struct ast* rdp_factor (struct rec_descent* parser) {
  log_info("rdp_factor");
  struct ast* expr = rdp_unary(parser);

  while (rd_is_next(parser, 0, TT_Star)
      || rd_is_next(parser, 0, TT_Slash)) {
    struct token op = rd_next(parser);
    struct ast* right = rdp_unary(parser);
    expr = AST_NEW(AST_BINARY_OP, expr, op, right);
  }

  return expr;
}

struct ast* rdp_unary (struct rec_descent* parser) {
  log_info("rdp_unary");
  struct ast* expr = rdp_postfix(parser);

  return expr;
}

struct ast* rdp_postfix (struct rec_descent* parser) {
  log_info("rdp_postfix");
  struct ast* expr = rdp_primary(parser);

  return expr;
}

struct ast* rdp_primary (struct rec_descent* parser) {
  log_info("rdp_primary");
  struct ast* expr = rdp_literal(parser);

  return expr;
}

struct ast* rdp_literal (struct rec_descent* parser) {
  log_info("rdp_literal");
  struct token token = rd_next(parser);

  enum token_type t = token.token_type;

  if (
    t == TT_String
    || t == TT_Char
    || t == TT_Integer
    || t == TT_Float
    || t == TT_Double
  ) {
    token_print(&token);
    return AST_NEW(AST_LITERAL, token);
  }

  log_todo("warn abou incorrect literal");
  return NULL;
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
