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

struct ast* rdp_block (struct rec_descent* parser);

struct ast* rdp_type (struct rec_descent* parser);
