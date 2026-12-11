#pragma once
#include "parser/scope.h"
#include "parser/ast.h"
#include "lexer/token.h"
#include "lexer/lexer.h"
#include "alias.h"
#include <stdbool.h>

// names defined right next to eachother are
// aliases (i.e, byte and u8)
// "u" to mean unsigned,
// nothing to mean signed
// (except for void & floats);
static char* BUILTIN_TYPES[] = {
  "void",
  "u0", // holy c reference *aura*

  "bool",
  "u1", // why anyone would ever use this is beyond me but its funny as shit

  "char",
  "i8",

  "byte",
  "u8",

  "short",
  "i16",

  "ushort",
  "u16",

  "int",
  "i32",

  "uint",
  "u32",

  "long",
  "i64",

  "ulong",
  "u64",

  "verylong",
  "longlong", // longlong like the movie longlegs no way
  "i128",     //  And I stood upon the sand of the sea,

  "uverylong", // i debated for a while with my friends over
  "ulonglong", // if i should name it verylong or longlong and
  "u128",      // i just ended up keeping both

  "tsize", // size_t but rustified i guess
  "usize",

  "float",
  "f32",

  "double",
  "f64",

  "longdouble", // puh puh PERFECT C interop (we love the 80bit float standard)
  "f128"
};

static usize BUILTIN_TYPES_LENGTH = sizeof BUILTIN_TYPES / sizeof *BUILTIN_TYPES;

struct parser {
  string src;

  struct ast* (*parse) (struct parser* parser);
  void (*free) (struct parser* parser);

  struct lexer lexer;

  struct token* hold; // stb_ds array

  struct scope* global_scope;
  struct scope* current_scope;
};

struct parser new_parser_base (string src, struct ast* (*parse) (struct parser* parser), void (*free) (struct parser* parser));

struct token parser_transform_token (struct parser* parser, struct token token);
void parser_ensure_holding (struct parser* parser, usize size);

struct token parser_next (struct parser* parser);
struct token parser_expect (struct parser* parser, enum token_type token_type);
struct token* parser_peek (struct parser* parser, usize amt);
bool parser_is_next (struct parser* parser, usize amt, enum token_type token_type);

void parser_add_global_symbol (struct parser* parser, struct token* token, enum symbol_type type, enum symbol_scope scope, struct ast* val_type);
void parser_add_local_symbol (struct parser* parser, struct token* token, enum symbol_type type, enum symbol_scope scope, struct ast* val_type);

void parser_push_scope (struct parser* parser);
void parser_pop_scope (struct parser* parser);
