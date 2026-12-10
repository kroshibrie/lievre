#pragma once
#include "lexer/token.h"
#include "parser/ast.h"
#include <stdbool.h>

enum symbol_type {
  ST_VARIABLE,
  ST_FUNCTION,
  ST_ENUM,
  ST_STRUCT,
  ST_BUILTIN,
};

enum symbol_scope {
  SS_GLOBAL,
  SS_PARAMETER,
  SS_LOCAL,
  SS_FOR_LOOP,
};

struct scope;

struct symbol {
  struct span span;

  enum symbol_type type;
  enum symbol_scope scope;

  struct ast* val_type;

  struct scope* owning_scope;
};

struct symbol symbol_new (struct span name, enum symbol_type type, enum symbol_scope scope, struct ast* val_type);

struct scope {
  struct scope* parent;

  struct scope** children; // stb_ds array

  struct span* occurrences; // stb_ds array

  struct { char* key; struct symbol value; }* symbols; // stb_ds hashtable
};

struct scope* scope_new ();
struct scope* scope_from_parent (struct scope* parent);
void scope_insert (struct scope* scope, struct symbol symbol);
struct symbol* scope_get (struct scope* scope, struct span* span);
bool scope_is_type (struct scope* scope, struct token* token);
struct scope* get_global (struct scope* scope);
struct span* get_first_occurrence (struct scope* scope, struct span* span);
void add_first_occurrence (struct scope* scope, struct span span);
bool are_spans_the_same (struct span* a, struct span* b);
void scope_print (struct scope* scope);
