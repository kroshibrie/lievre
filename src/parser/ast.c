#include "parser/ast.h"
#include <stdio.h>
#include <stdlib.h>

struct ast* ast_new (struct ast ast) {
  struct ast* ptr = malloc(sizeof(struct ast));
  if (ptr) *ptr = ast;
  return ptr;
}

#define _AST_CASE(tag) \
  case tag: \
    struct tag data = ast.data.tag;

void ast_print (struct ast* ptr) {
  struct ast ast = *ptr;
  switch (ast.tag) {
    _AST_CASE(AST_LHS) {
      printf("LHS {%s}", data.symbol.span);
      return;
    }
  }
}

void ast_free (struct ast* ptr) {
  // placeholder for now as i dont really want
  // to impl every single type of ast for now
  free(ptr);
}
