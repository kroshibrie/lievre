#pragma once

// ast.h :
//
// abstract syntax tree (ast) type & spec definitions

#include "lexer/token.h"
#include <stdbool.h>

struct ast;

#define _AST_DEF(tag, ...) struct tag {__VA_ARGS__} tag
#define _AST_DEF_EMPTY(tag) _AST_DEF(tag, char dummy;) // <-- dummy char needed for
                                                       // empty ast nodes since C
                                                       // doesn't natively support
                                                       // empty structs (bummer)

// defined in the order they're defined in spec/new_grammar.ebnf,
// "alias symbols" marked by starting (group) and ending (-group)
// comments.
//
// practically speaking, this is decently unsafe as we are
// not utilizing the C type system to our advantage to check
// for possible AST malformation. however, this is fine because
// the C type system sucks major ass.
//
// this could all be solved if C had tagged unions (i might
// steal that for liev, but probably as a postmortem of sorts)

// tagged union structure based on
// https://keleshev.com/abstract-syntax-tree-an-example-in-c/
// (more on that blog in the --credits flag) (or cli.h)

struct ast {
  enum ast_tag {
    AST_NULL, // <-- used by ast_is_one_of, unused elsewhere

    AST_PROGRAM,

    AST_PARAMETER,
    AST_PARAM_LIST,

    AST_FUNC_SIGN,
    AST_FUNC_DECL,

    AST_STRUCT_FIELD,
    AST_STRUCT_DECL,
    AST_ENUM_DECL,

    // statement
    AST_NULL_STMT,
    AST_RETURN_STMT,
    AST_CONTINUE_STMT,
    AST_BREAK_STMT,

    AST_IF_STMT,
    AST_UNLESS_STMT,
    AST_ELIF_CLAUSE,
    AST_ELSE_CLAUSE,

    AST_WHILE_STMT,
    AST_UNTIL_STMT,
    AST_DO_WHILE_STMT,
    AST_DO_UNTIL_STMT,

    AST_ASSIGN_STMT,
    AST_MOVE_STMT,

    AST_EXPR_STMT,

    AST_BLOCK,
    // -statement

    // lhs
    AST_LHS,
    AST_LHS_INDEX,
    AST_LHS_DOT,
    AST_LHS_ARROW,
    // -lhs

    // expression
    AST_EXPR_LIST,

    AST_INPLACE_OP,
    AST_TERNARY_OP,
    AST_BINARY_OP,
    AST_UNARY_OP,

    AST_FUNC_CALL,
    AST_LITERAL,
    // -expression

    // types
    AST_TYPE,
    AST_POINTER_TYPE,
    // -types

    // compound literals
    AST_STRUCT_LITERAL,
    AST_DESIGNATED_INIT,
    AST_ARRAY_LITERAL,
    // -compound literals
  } tag;
  union {
    _AST_DEF(AST_PROGRAM, struct ast** contents;);

    _AST_DEF(AST_PARAMETER,  struct ast* type; struct token symbol;);
    _AST_DEF(AST_PARAM_LIST, struct ast** params;);

    _AST_DEF(AST_FUNC_SIGN, struct ast* type; struct token symbol; struct ast* param_list;);
    _AST_DEF(AST_FUNC_DECL, struct ast* func_sign; struct ast* block;);

    _AST_DEF(AST_STRUCT_FIELD, struct ast* type; struct token symbol;);
    _AST_DEF(AST_STRUCT_DECL, struct token symbol; struct ast** fields;);
    _AST_DEF(AST_ENUM_DECL, struct token symbol; struct token* variants;);

    // statement
    _AST_DEF_EMPTY(AST_NULL_STMT);
    _AST_DEF(AST_RETURN_STMT, struct ast* expression;);
    _AST_DEF_EMPTY(AST_CONTINUE_STMT);
    _AST_DEF_EMPTY(AST_BREAK_STMT);

    _AST_DEF(AST_IF_STMT,     struct ast* expression; struct ast* block; struct ast** elif_clauses; struct ast* else_clause;);
    _AST_DEF(AST_UNLESS_STMT, struct ast* expression; struct ast* block; struct ast** elif_clauses; struct ast* else_clause;);
    _AST_DEF(AST_ELIF_CLAUSE, struct ast* expression; struct ast* block;);
    _AST_DEF(AST_ELSE_CLAUSE, struct ast* block;);

    _AST_DEF(AST_WHILE_STMT,    struct ast* expression; struct ast* block;);
    _AST_DEF(AST_UNTIL_STMT,    struct ast* expression; struct ast* block;);
    _AST_DEF(AST_DO_WHILE_STMT, struct ast* block; struct ast* expression;);
    _AST_DEF(AST_DO_UNTIL_STMT, struct ast* block; struct ast* expression;);

    _AST_DEF(AST_ASSIGN_STMT, struct ast* lhs; struct ast* expression;);
    _AST_DEF(AST_MOVE_STMT,   struct ast* lhs; struct ast* expression;);

    _AST_DEF(AST_EXPR_STMT, struct ast* expression;);

    _AST_DEF(AST_BLOCK, struct ast** statements;);
    // -statement

    // lhs
    _AST_DEF(AST_LHS,       struct token symbol;);
    _AST_DEF(AST_LHS_INDEX, struct ast* lhs; struct ast* indexer;);
    _AST_DEF(AST_LHS_DOT,   struct ast* lhs; struct ast* rhs;);
    _AST_DEF(AST_LHS_ARROW, struct ast* lhs; struct ast* rhs;);
    // -lhs

    // expression
    _AST_DEF(AST_EXPR_LIST, struct ast** expressions;);

    _AST_DEF(AST_INPLACE_OP, struct ast* lhs; struct token op; struct ast* expression;);
    _AST_DEF(AST_TERNARY_OP, struct ast* expression; struct ast* if_true; struct ast* if_false;);
    _AST_DEF(AST_BINARY_OP,  struct ast* left; struct token op; struct ast* right;);
    _AST_DEF(AST_UNARY_OP,   struct ast* expression; struct token op;);

    _AST_DEF(AST_FUNC_CALL, struct ast* lhs; struct ast* expr_list;);
    _AST_DEF(AST_LITERAL,   struct token literal;);
    // -expression

    // types
    _AST_DEF(AST_TYPE, struct token type;);
    _AST_DEF(AST_POINTER_TYPE, struct ast* type;);
    // -types

    // compound literals
    _AST_DEF(AST_STRUCT_LITERAL, struct ast** designated_inits;);
    _AST_DEF(AST_DESIGNATED_INIT, struct token symbol; struct ast* expression;);
    _AST_DEF(AST_ARRAY_LITERAL, struct ast* expr_list;);
    // -compound literals
  } data;
};

// ^ also, what i'm calling "alias symbols" in the ebnf
// spec (i.e, "statement", "lhs", "decl_stmt", etc..)
// are not included here as we can take advantage of
// C's shitty type system to expand them at parse-time.
//
// this comes with the added headache, however, of having
// to manually keep track of anything the ast node could
// be at that particular space.
//
// to help with keeping track, field names inside the union
// structs are named after the desired ast node type inside.
//
// i might add some sort of assert function that just
// checks if the ast node is of a valid type and then
// introduce the alias symbols that way (i.e, ENSURE_STMT(ast),
// or something along those lines (ensure? assert?))
//
// also, for vector (dynamic array) types, a double ast
// pointer is used (struct ast**) to refer to a stb_ds array
// (or, for token arrays, just a token*)

#define AST_NEW(tag, ...) \
  ast_new((struct ast){tag,{.tag=(struct tag){__VA_ARGS__}}})
#define AST_NEW_EMPTY(tag) AST_NEW(tag, '\0')
struct ast* ast_new (struct ast ast);
void ast_print (struct ast* ptr);
void ast_free (struct ast* ptr);
bool ast_is (struct ast* ptr, enum ast_tag tag);
bool ast_is_one_of (struct ast* ptr, enum ast_tag* tag);

// pre-made general use subgroups to use with
// ast_is_one_of to check for alias symbols

static enum ast_tag AST_SG_STATEMENT[] = {
  AST_NULL_STMT,
  AST_RETURN_STMT,
  AST_CONTINUE_STMT,
  AST_BREAK_STMT,

  AST_IF_STMT,
  AST_UNLESS_STMT,

  AST_WHILE_STMT,
  AST_UNTIL_STMT,
  AST_DO_WHILE_STMT,
  AST_DO_UNTIL_STMT,

  AST_ASSIGN_STMT,
  AST_MOVE_STMT,

  AST_NULL
};

static enum ast_tag AST_SG_LHS[] = {
  AST_LHS,
  AST_LHS_INDEX,
  AST_LHS_DOT,
  AST_LHS_ARROW,

  AST_NULL
};

static enum ast_tag AST_SG_EXPRESSION[] = {
  AST_INPLACE_OP,
  AST_TERNARY_OP,
  AST_BINARY_OP,
  AST_UNARY_OP,

  AST_FUNC_CALL,
  AST_LITERAL,

  AST_LHS,
  AST_LHS_INDEX,
  AST_LHS_DOT,
  AST_LHS_ARROW,

  AST_NULL
};

static enum ast_tag AST_SG_TYPES[] = {
  AST_TYPE,
  AST_POINTER_TYPE,

  AST_NULL
};

static enum ast_tag AST_SG_COMP_LITERAL[] = {
  AST_STRUCT_LITERAL,
  AST_ARRAY_LITERAL,

  AST_NULL
};

// will add more as needed
