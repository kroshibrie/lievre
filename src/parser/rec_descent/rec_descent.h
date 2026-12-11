#include "parser/parser.h"

struct rec_descent {
  struct parser base;
};

struct rec_descent* rec_descent_new (string src);

struct ast* rec_descent_parse (struct parser* parser);
void rec_descent_free (struct parser* parser);

// helper aliases
struct token rd_next (struct rec_descent* parser);
struct token rd_expect (struct rec_descent* parser, enum token_type token_type);
struct token* rd_peek (struct rec_descent* parser, usize amt);
bool rd_is_next(struct rec_descent* parser, usize amt, enum token_type token_type);
void rd_push_scope (struct rec_descent* parser);
void rd_pop_scope (struct rec_descent* parser);
struct parser* rd_cast (struct rec_descent* parser);

struct ast* rdp_program (struct rec_descent* parser);
struct ast* rdp_toplevel (struct rec_descent* parser);
struct ast* rdp_parameter (struct rec_descent* parser);
struct ast* rdp_param_list (struct rec_descent* parser);
struct ast* rdp_func_sign (struct rec_descent* parser);
struct ast* rdp_func_decl (struct rec_descent* parser);
struct ast* rdp_struct_field (struct rec_descent* parser);
struct ast* rdp_struct_decl (struct rec_descent* parser);
struct ast* rdp_enum_decl (struct rec_descent* parser);

struct ast* rdp_null_stmt (struct rec_descent* parser);
struct ast* rdp_return_stmt (struct rec_descent* parser);
struct ast* rdp_continue_stmt (struct rec_descent* parser);
struct ast* rdp_break_stmt (struct rec_descent* parser);

struct ast* rdp_if_stmt (struct rec_descent* parser);
struct ast* rdp_unless_stmt (struct rec_descent* parser);
struct ast* rdp_elif_clause (struct rec_descent* parser);
struct ast* rdp_else_clause (struct rec_descent* parser);

struct ast* rdp_while_stmt (struct rec_descent* parser);
struct ast* rdp_until_stmt (struct rec_descent* parser);
struct ast* rdp_do_while_stmt (struct rec_descent* parser);
struct ast* rdp_do_until_stmt (struct rec_descent* parser);

struct ast* rdp_expr_stmt (struct rec_descent* parser);

struct ast* rdp_block (struct rec_descent* parser);

struct ast* rdp_statement (struct rec_descent* parser);

struct ast* rdp_expression (struct rec_descent* parser);
struct ast* rdp_inplace (struct rec_descent* parser);
struct ast* rdp_ternary (struct rec_descent* parser);
struct ast* rdp_logical_or (struct rec_descent* parser);
struct ast* rdp_logical_and (struct rec_descent* parser);
struct ast* rdp_bitwise_or (struct rec_descent* parser);
struct ast* rdp_bitwise_xor (struct rec_descent* parser);
struct ast* rdp_bitwise_and (struct rec_descent* parser);
struct ast* rdp_equality (struct rec_descent* parser);
struct ast* rdp_comparison (struct rec_descent* parser);
struct ast* rdp_bitwise_shift (struct rec_descent* parser);
struct ast* rdp_term (struct rec_descent* parser);
struct ast* rdp_factor (struct rec_descent* parser);
struct ast* rdp_unary (struct rec_descent* parser);
struct ast* rdp_postfix (struct rec_descent* parser);
struct ast* rdp_primary (struct rec_descent* parser);
struct ast* rdp_literal (struct rec_descent* parser);
struct ast* rdp_type (struct rec_descent* parser);
