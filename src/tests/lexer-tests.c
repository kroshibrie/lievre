#include <stdio.h>
#include "tests/lexer-tests.h"
#include "lexer/lexer.h"
#include "alias.h"
#include "lexer/token.h"
#include <sys/time.h>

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
  },

  {
    "This should fail",
    "$",
    NULL
  }
};

static usize LEXER_TESTS_LENGTH = sizeof LEXER_TESTS / sizeof LEXER_TESTS[0];

#if defined(__MINGW32__) || defined(__MINGW64__)
  #define my_gettimeofday mingw_gettimeofday
#else
  #define my_gettimeofday gettimeofday
#endif

bool test_lexer (struct lexer_test* test) {
  bool should_expect = true;
  if (test->expect == NULL) should_expect = false;

  struct timeval start, stop;
  my_gettimeofday(&start, NULL);
  struct lexer lexer = new_lexer(sdsnew(test->src));

  bool passes = true;
  char failmsg[1024] = "";
  usize idx = 0;
  if (should_expect) {
    struct token next_token = lexer_next(&lexer);
    while (test->expect[idx] != TT_EOF && next_token.token_type != TT_EOF) {
      enum token_type next = next_token.token_type;
      if (test->expect[idx] != next) {
        passes = false;
        sprintf(failmsg, WHITE "Expected " BLUE "%s" WHITE " but got " BLUE "%s" WHITE " at index " BLUE "%li." RESET, 
            get_token_type_data(test->expect[idx])->name,
            get_token_type_data(next)->name, idx);
        break;
      }
      ++idx;
      next_token = lexer_next(&lexer);
    }
  } else {
    struct token next_token = lexer_next(&lexer);
    enum token_type next = next_token.token_type;
    while (next != TT_EOF) {
      next_token = lexer_next(&lexer);
      next = next_token.token_type;
    }
  }
  gettimeofday(&stop, NULL);

  if (should_expect) {
    printf(WHITE "\n # " BLUE); printf(test->name);
  } else {
    printf(WHITE "\n # " MAGENTA); printf(test->name); printf(WHITE " (time benchmark)");
  }
  printf(WHITE "\n |  in: " RESET); printf(test->src);
  printf(WHITE "\n | ");

  if (should_expect) {
    if (passes) {
      printf(WHITE "\n : " GREEN "PASSES!");
      printf(WHITE "\n |   " RESET "Took " BLUE "%lu " WHITE "us!", (stop.tv_sec - start.tv_sec) * 1000000 + stop.tv_usec - start.tv_usec);
    } else {
      printf(WHITE "\n : " RED "fails :(");
      printf(WHITE "\n $   " RESET "%s", failmsg);
    }
  } else {
    printf(WHITE "\n |   " RESET "Took " MAGENTA "%lu " WHITE "us!", (stop.tv_sec - start.tv_sec) * 1000000 + stop.tv_usec - start.tv_usec);
  }

  printf(RESET "\n\n");
  return passes;
}

void test_lexer_all () {
  u32 passed = 0;
  for (usize i = 0; i < LEXER_TESTS_LENGTH; ++i) {
    passed += (u32)test_lexer(&(LEXER_TESTS[i]));
  }
  printf(BLUE "\n tests passed" WHITE ": " RESET "%i" WHITE "/" RESET "%ld\n", passed, LEXER_TESTS_LENGTH);
}
