#include "parser/ast.h"
#include <stdio.h>
#include <stdlib.h>
#include "alias.h"
#include <stdbool.h>
#include "stb_ds.h"

struct ast* ast_new (struct ast ast) {
  struct ast* ptr = malloc(sizeof(struct ast));
  if (ptr) *ptr = ast;
  return ptr;
}

#define _AST_PRINT_DEFAULT(tag) \
  case tag: { \
    printf(#tag); \
    return; \
  }

#define _AST_DEFAULT_CASE \
  default: {\
    printf("Unknown/unimplemented AST type %d.\n", ast.tag); \
    return; \
  }

#define _AST_DATA(tag) struct tag data = ast.data.tag; printf("Getting data for %s\n", #tag);

void ast_print (struct ast* ptr) {
  struct ast ast = *ptr;
  switch (ast.tag) {
    case AST_PROGRAM: {
      _AST_DATA(AST_PROGRAM);

      printf("AST_PROGRAM {\n");

      usize len = arrlenu(data.contents);
      for (usize i = 0; i < len; ++i) {
        ast_print(data.contents[i]);
        printf("\n");
      }

      printf("}\n");
      return;
    }

    case AST_PARAMETER: {
      _AST_DATA(AST_PARAMETER);

      printf("AST_PARAMETER {");
    }

    case AST_LHS: {
      _AST_DATA(AST_LHS);
      printf("LHS {");
      token_print(&(data.symbol));
      printf("}");
      return;
    }

    _AST_PRINT_DEFAULT(AST_NULL_STMT) {}
    _AST_DEFAULT_CASE {}
  }
}

void ast_free_array (struct ast** array) {
  usize len = arrlenu(array);
  for (usize i = 0; i < len; ++i) {
    ast_free(array[i]);
  }
  arrfree(array);
}

void ast_free (struct ast* ptr) {
  if (ptr == NULL) return;
  struct ast ast = *ptr;
  switch (ast.tag) {
    case AST_PROGRAM: {
      _AST_DATA(AST_PROGRAM);
      ast_free_array(data.contents);
      return;
    }

    case AST_PARAMETER: {
      _AST_DATA(AST_PARAMETER);
      ast_free(data.type);
      return;
    }

    case AST_PARAM_LIST: {
      _AST_DATA(AST_PARAM_LIST);
      ast_free_array(data.params);
      return;
    }

    case AST_FUNC_SIGN: {
      _AST_DATA(AST_FUNC_SIGN);
      ast_free(data.type);
      ast_free(data.param_list);
      return;
    }

    case AST_FUNC_DECL: {
      _AST_DATA(AST_FUNC_DECL);
      ast_free(data.func_sign);
      ast_free(data.block);
      return;
    }

    case AST_STRUCT_FIELD: {
      _AST_DATA(AST_STRUCT_FIELD);
      ast_free(data.type);
      return;
    }

    case AST_STRUCT_DECL: {
      _AST_DATA(AST_STRUCT_DECL);
      ast_free_array(data.fields);
      return;
    }

    case AST_ENUM_DECL: {
      _AST_DATA(AST_ENUM_DECL);
      arrfree(data.variants);
      return;
    }

    case AST_RETURN_STMT: {
      _AST_DATA(AST_RETURN_STMT);
      ast_free(data.expression);
      return;
    }

    case AST_IF_STMT: {
      _AST_DATA(AST_IF_STMT);
      ast_free(data.expression);
      ast_free(data.block);
      ast_free_array(data.elif_clauses);
      ast_free(data.else_clause);
      return;
    }

    case AST_UNLESS_STMT: {
      _AST_DATA(AST_UNLESS_STMT);
      ast_free(data.expression);
      ast_free(data.block);
      ast_free_array(data.elif_clauses);
      ast_free(data.else_clause);
      return;
    }

    case AST_ELIF_CLAUSE: {
      _AST_DATA(AST_ELIF_CLAUSE);
      ast_free(data.expression);
      ast_free(data.block);
      return;
    }

    case AST_ELSE_CLAUSE: {
      _AST_DATA(AST_ELSE_CLAUSE);
      ast_free(data.block);
      return;
    }

    case AST_WHILE_STMT: {
      _AST_DATA(AST_WHILE_STMT);
      ast_free(data.expression);
      ast_free(data.block);
      return;
    }

    case AST_UNTIL_STMT: {
      _AST_DATA(AST_UNTIL_STMT);
      ast_free(data.expression);
      ast_free(data.block);
      return;
    }

    case AST_DO_WHILE_STMT: {
      _AST_DATA(AST_DO_WHILE_STMT);
      ast_free(data.block);
      ast_free(data.expression);
      return;
    }

    case AST_DO_UNTIL_STMT: {
      _AST_DATA(AST_DO_UNTIL_STMT);
      ast_free(data.block);
      ast_free(data.expression);
      return;
    }

    case AST_ASSIGN_STMT: {
      _AST_DATA(AST_ASSIGN_STMT);
      ast_free(data.lhs);
      ast_free(data.expression);
      return;
    }

    case AST_MOVE_STMT: {
      _AST_DATA(AST_MOVE_STMT);
      ast_free(data.lhs);
      ast_free(data.expression);
      return;
    }

    case AST_EXPR_STMT: {
      _AST_DATA(AST_EXPR_STMT);
      ast_free(data.expression);
      return;
    }

    case AST_BLOCK: {
      _AST_DATA(AST_BLOCK);
      ast_free_array(data.statements);
      return;
    }

    case AST_LHS_INDEX: {
      _AST_DATA(AST_LHS_INDEX);
      ast_free(data.lhs);
      ast_free(data.indexer);
      return;
    }

    case AST_LHS_DOT: {
      _AST_DATA(AST_LHS_DOT);
      ast_free(data.lhs);
      ast_free(data.rhs);
      return;
    }

    case AST_LHS_ARROW: {
      _AST_DATA(AST_LHS_ARROW);
      ast_free(data.lhs);
      ast_free(data.rhs);
      return;
    }

    case AST_EXPR_LIST: {
      _AST_DATA(AST_EXPR_LIST);
      ast_free_array(data.expressions);
      return;
    }

    case AST_INPLACE_OP: {
      _AST_DATA(AST_INPLACE_OP);
      ast_free(data.lhs);
      ast_free(data.expression);
      return;
    }

    case AST_TERNARY_OP: {
      _AST_DATA(AST_TERNARY_OP);
      ast_free(data.expression);
      ast_free(data.if_true);
      ast_free(data.if_false);
      return;
    }

    case AST_BINARY_OP: {
      _AST_DATA(AST_BINARY_OP);
      ast_free(data.left);
      ast_free(data.right);
      return;
    }

    case AST_UNARY_OP: {
      _AST_DATA(AST_UNARY_OP);
      ast_free(data.expression);
      return;
    }

    case AST_FUNC_CALL: {
      _AST_DATA(AST_FUNC_CALL);
      ast_free(data.lhs);
      ast_free(data.expr_list);
      return;
    }

    case AST_POINTER_TYPE: {
      _AST_DATA(AST_POINTER_TYPE);
      ast_free(data.type);
      break;
    }

    case AST_STRUCT_LITERAL: {
      _AST_DATA(AST_STRUCT_LITERAL);
      ast_free_array(data.designated_inits);
      return;
    }

    case AST_DESIGNATED_INIT: {
      _AST_DATA(AST_DESIGNATED_INIT);
      ast_free(data.expression);
      return;
    }

    case AST_ARRAY_LITERAL: {
      _AST_DATA(AST_ARRAY_LITERAL);
      ast_free(data.expr_list);
      return;
    }

    default: {
      printf("Free passthrough\n");
      break;
    }
  }

  printf("Freed node\n");
  // placeholder for now as i dont really want
  // to impl every single type of ast for now
  free(ptr);
}

bool ast_is (struct ast* ptr, enum ast_tag tag) {
  return ptr->tag == tag;
}

bool ast_is_one_of (struct ast* ptr, enum ast_tag* tag) {
  usize i = 0;
  while (tag[i] != AST_NULL) {
    if (ast_is(ptr, tag[i])) return true;
    ++i;
  }

  return false;
}
