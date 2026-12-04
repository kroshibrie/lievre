#include "lexer/token.h"
#include "parser/ast.h"

enum symbol_type {
  ST_VARIABLE,
  ST_FUNCTION,
  ST_ENUM,
  ST_STRUCT,
};

enum symbol_scope {
  SS_GLOBAL,
  SS_PARAMETER,
  SS_LOCAL,
  SS_FOR_LOOP,
};

struct symbol {
  struct span* name;

  enum symbol_type type;
  enum symbol_scope scope;

  struct ast* val_type;
};

struct symbol symbol_new (struct span* name, enum symbol_type type, enum symbol_scope scope, struct ast* val_type);

struct scope {
  struct scope* parent;

  struct scope** children; // stb_ds array

  struct {char*; struct symbol}* symbols;
};

struct scope* scope_new ();
struct scope* scope_from_parent (struct scope* parent);
void scope_insert (struct symbol symbol);
