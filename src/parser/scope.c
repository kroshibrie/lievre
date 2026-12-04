#include "lexer/token.h"

struct symbol symbol_new (struct span* name, enum symbol_type type, enum symbol_scope scope, struct ast* val_type) {
  return (struct symbol){
    name,
    type,
    scope,
    val_type
  };
}

struct scope* scope_new () {
  struct scope* scope = malloc(sizeof(struct scope));
  scope->parent = NULL;
  scope->children = NULL;
  scope->symbols = NULL;
  return scope;
}

struct scope* scope_from_parent (struct scope* parent) {
  struct scope scope = scope_new();

  scope->parent = parent;
  if (parent) {
    parent->children = arrput(parent->children, scope);
  }

  return scope;
}

void scope_insert (struct symbol symbol) {
  
}
