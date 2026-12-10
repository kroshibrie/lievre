#include "parser/scope.h"
#include "lexer/token.h"
#include "stb_ds.h"
#include "log.h"
#include <stdlib.h>
#include <stdbool.h>

struct symbol symbol_new (struct span name, enum symbol_type type, enum symbol_scope scope, struct ast* val_type) {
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
  scope->occurrences = NULL;
  return scope;
}

struct scope* scope_from_parent (struct scope* parent) {
  struct scope* scope = scope_new();

  scope->parent = parent;
  if (parent) {
    arrput(parent->children, scope);
  }

  return scope;
}

void scope_insert (struct scope* scope, struct symbol symbol) {
  log_info("registering symbol...");
  struct span* span = get_first_occurrence(scope, &(symbol.span));
  log_info("got first occurrence");
  if (span != NULL) {
    log_todo("error about symbol already being defined");
    return;
  }
  struct symbol* potential_symbol = scope_get(scope, &(symbol.span));
  if (potential_symbol != NULL) {
    log_todo("warn about shadowing");
  }
  hmput(scope->symbols, symbol.span.ptr, symbol);
  add_first_occurrence(scope, symbol.span);
  scope_print(scope);
}

struct symbol* scope_get (struct scope* scope, struct span* og_span) {
  struct span* span = get_first_occurrence(scope, og_span);
  if (span != NULL && hmgeti(scope->symbols, span->ptr) >= 0) {
    // key exists
    return &(hmgetp(scope->symbols, span->ptr)->value);
  } else {
    // key doesnt exist
    if (scope->parent) {
      return scope_get(scope->parent, og_span);
    } else {
      // doesnt have parent (is global scope)
      return NULL;
    }
  }
}

bool scope_is_type (struct scope* scope, struct token* token) {
  struct symbol* symbol = scope_get(scope, &(token->span));

  if (symbol == NULL) return false; // doesnt exist, probably an identifier

  return symbol->type == ST_ENUM || symbol->type == ST_STRUCT || symbol->type == ST_BUILTIN;
}

struct scope* get_global (struct scope* scope) {
  if (scope->parent == NULL) return scope;
  return get_global(scope->parent);
}

struct span* get_first_occurrence(struct scope* scope, struct span* span) {
  log_info("getting first occurrence");
  log_warn("BEFORE:");
  scope_print(scope);
  span_print("of:", span);
  for (usize i = 0; i < arrlenu(scope->occurrences); ++i) {
    if (are_spans_the_same(&(scope->occurrences[i]), span)) {
      log_warn("AFTER:");
      scope_print(scope);
      log_info("first occurrence found!");
      return &(scope->occurrences[i]);
    }
  }
  log_warn("AFTER:");
  scope_print(scope);

  log_info("first occurrence not found");
  return NULL;
}

void add_first_occurrence(struct scope* scope, struct span span) {
  log_info("first occurrence added!");
  span_print("ADDED ADDDED ADDED ADDEDA DE DA DE  SAG SD G S GS added:", &span);
  arrput(scope->occurrences, span);
}

bool are_spans_the_same(struct span* a, struct span* b) {
  log_info("comparing spans");
  log_debug("%p %i", a, a->length);
  log_debug("%p %i", b, b->length);
  span_print("a:", a);
  span_print("b:", b);
  if (a->length != b->length) return false;
  for (usize i = 0; i < a->length; ++i) {
    if (a->ptr[i] != b->ptr[i]) return false;
  }
  return true;
}

void scope_print (struct scope* scope) {
  for (usize i = 0; i < arrlenu(scope->occurrences); ++i) {
    log_trace("%i: %p %i", i, scope->occurrences[i].ptr, scope->occurrences[i].length);
    span_print("> ", &(scope->occurrences[i]));
  }
}
