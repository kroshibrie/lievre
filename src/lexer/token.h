#pragma once

// token.h :
//
// lexical token type, info & spec definition

#include "alias.h"
#include <string.h>
#include <stdlib.h>

enum token_type {
  TT_EOF,

  // type type
  TT_Type,

  // string? types
  TT_Symbol,
  TT_String,

  // number types
  TT_Char,
  TT_Integer,
  TT_Float,
  TT_Double,

  // value keywords
  TT_True,
  TT_False,
  TT_Null,

  // arithmetic
  TT_Plus,
  TT_Dash,
  TT_Star,
  TT_Slash,

  // grouping
  TT_LParen,
  TT_RParen,
  TT_LBracket,
  TT_RBracket,
  TT_LBrace,
  TT_RBrace,

  // comparison
  TT_Equals,
  TT_EqualsEquals,
  TT_BangEquals,

  TT_Greater,
  TT_Lesser,
  TT_GreaterEquals,
  TT_LesserEquals,

  // the rest
  TT_Bang,

  TT_Colon,

  TT_Dot,
  TT_Question,
  TT_RightArrow,
  TT_LeftArrow,
  TT_Percent,
  TT_Ampersand

  TT_Semicolon,
  TT_Ampersand,

  TT_GreaterGreater,
  TT_LesserLesser,

  TT_Comma,

  // keywords
  TT_KW_Struct,
  TT_KW_Enum,
  TT_KW_If,
  TT_KW_Unless,
  TT_KW_Elif,
  TT_KW_Else,
  TT_KW_While,
  TT_KW_Until,
  TT_KW_Do,
  TT_KW_Return,
  TT_KW_Break,
  TT_KW_Continue
};

struct token_type_data {
  enum token_type token_type;
  char* id;
  char* name;
};

static struct token_type_data TOKEN_TYPE_TO_NAME[] = {
  { TT_EOF,    "TT_EOF",    "End of file marker" },

  { TT_Type,   "TT_Type",   "Type"    },
  { TT_Symbol, "TT_Symbol", "Identifier"         },
  { TT_String, "TT_String", "String literal"     },

  { TT_Char,    "TT_Char",    "Character literal"                       },
  { TT_Integer, "TT_Integer", "Integer literal"                         },
  { TT_Float,   "TT_Float",   "Floating point literal"                  },
  { TT_Double,  "TT_Double",  "Double precision floating point literal" },

  { TT_True,  "TT_True",  "True literal" },
  { TT_False, "TT_False", "False literal" },
  { TT_Null,  "TT_Null",  "Null literal"},

  { TT_Plus,  "TT_Plus",  "+" },
  { TT_Dash,  "TT_Dash",  "-" },
  { TT_Star,  "TT_Star",  "*" },
  { TT_Slash, "TT_Slash", "/" },

  { TT_LParen,   "TT_Lparen",   "(" },
  { TT_RParen,   "TT_Rparen",   ")" },
  { TT_LBracket, "TT_LBracket", "[" },
  { TT_RBracket, "TT_RBracket", "]" },
  { TT_LBrace,   "TT_LBrace",   "{" },
  { TT_RBrace,   "TT_RBrace",   "}" },

  { TT_Equals,  "TT_Equals", "=" },
  { TT_EqualsEquals, "TT_EqualsEquals", "==" },
  { TT_BangEquals, "TT_BangEquals", "!=" },
  { TT_Greater, "TT_Greater", ">" },
  { TT_Lesser,  "TT_Lesser",  "<" },
  { TT_GreaterEquals, "TT_GreaterEquals", ">=" },
  { TT_LesserEquals, "TT_LesserEquals", "<=" },

  { TT_Bang, "TT_Bang", "!" },
  { TT_Colon, "TT_Colon", ":" },
  { TT_Dot, "TT_Dot", "." },
  { TT_Question, "TT_Question", "?"},
  { TT_RightArrow, "TT_RightArrow", "->" },
  { TT_LeftArrow, "TT_LeftArrow", "<-" },
  { TT_Percent, "TT_Percent", "%" },
  { TT_Ampersand, "TT_Ampersand", "&" },

  { TT_Semicolon, "TT_Semicolon", ";" },
  { TT_Ampersand, "TT_Ampersand", "&" },

  { TT_GreaterGreater, "TT_GreaterGreater", ">>" },
  { TT_LesserLesser, "TT_LesserLesser", "<<" },

  { TT_Comma, "TT_Comma", "," },

  { TT_KW_Struct,   "TT_KW_Struct",   "'struct'"   },
  { TT_KW_Enum,     "TT_KW_Enum",     "'enum'"     },
  { TT_KW_If,       "TT_KW_If",       "'if'"       },
  { TT_KW_Unless,   "TT_KW_Unless",   "'unless'"   },
  { TT_KW_Elif,     "TT_KW_Elif",     "'elif'"     },
  { TT_KW_Else,     "TT_KW_Else",     "'else'"     },
  { TT_KW_While,    "TT_KW_While",    "'while'"    },
  { TT_KW_Until,    "TT_KW_Until",    "'until'"    },
  { TT_KW_Do,       "TT_KW_Do",       "'do'"       },
  { TT_KW_Return,   "TT_KW_Return",   "'return'"   },
  { TT_KW_Break,    "TT_KW_Break",    "'break'"    },
  { TT_KW_Continue, "TT_KW_Continue", "'continue'" },

};

static inline struct token_type_data* get_token_type_data (enum token_type token_type) {
  return &(TOKEN_TYPE_TO_NAME[token_type]);
}

static inline char* get_token_type_name (enum token_type token_type) {
  return get_token_type_data(token_type)->name;
}

struct span {
  char* ptr;
  usize length;
};

char* span_sprint (struct span* span);
char* span_print (char* before, struct span* span);

struct token {
  enum token_type token_type;
  struct span span;
  u32 ln;
  u32 ch;
};

struct token new_token (enum token_type token_type, struct span span, u32 ln, u32 ch);
void token_print (struct token* token);

#define EOF_TOK ((struct token){TT_EOF, (struct span){NULL, 0}, 0, 0})
