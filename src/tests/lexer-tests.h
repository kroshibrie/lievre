#pragma once

#include "lexer/token.h"
#include <stdbool.h>

struct lexer_test {
  char* name;
  char* src;
  enum token_type* expect;
};

static struct lexer_test LEXER_TESTS[] = {
  {
    "All tokens",
    "abc 123 123.0 123.0f ( ) [ ] { } ; =",
    (enum token_type[]) { TT_Symbol, TT_Integer, TT_Double, TT_Float, TT_LParen,
    TT_RParen, TT_LBracket, TT_RBracket, TT_LBrace, TT_RBrace,
    TT_Semicolon, TT_Equals, TT_EOF}
  },

  {
    "Function signature",
    "int main ()",
    (enum token_type[]) { TT_Symbol, TT_Symbol, TT_LParen, TT_RParen, TT_EOF }
  },

  {
    "Function definition",
    "int main (int argv, char** argc) { printf(\"Hello, World!\\n\"); return 0; }",
    (enum token_type[]) { TT_Symbol, TT_Symbol, TT_LParen, TT_Symbol, TT_Symbol, TT_Comma,
    TT_Symbol, TT_Star, TT_Star, TT_Symbol, TT_RParen, TT_LBrace, TT_Symbol, TT_LParen,
    TT_String, TT_RParen, TT_Semicolon, TT_Symbol, TT_Integer, TT_Semicolon, TT_RBrace,
    TT_EOF }
  },

  {
    "Spamming shit",
    "a a a a a a a a a a a   45 543 254 35 215 436 43 61 45 3 15 435 14 354 316 43 164 35 43 15643 6 34 164 6.46 43.4 15 4.16 34.643 1643.64 3 gf gfds g dfsg rdsg rds grd sg rsdg rd sgxr dsg rds gxrds grsd gr dsgx rd sxgr dsg xr dsxg rds grd sgr dxsg rds xgr sdxg rd xgrds gxr dsg rdsg xrds xgr dsgx rdsxg rs gr sxg rdsg rds h dshvf dh fvdh t h sdh d ghsd ",
    NULL
  }
};

static usize LEXER_TESTS_LENGTH = sizeof LEXER_TESTS / sizeof LEXER_TESTS[0];

bool test_lexer (struct lexer_test* test);
void test_lexer_all ();
