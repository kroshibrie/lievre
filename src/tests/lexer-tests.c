#include <stdio.h>
#include "tests/lexer-tests.h"
#include "lexer/lexer.h"
#include "alias.h"
#include "lexer/token.h"
#include <time.h>

#define gettimeofday mingw_gettimeofday

bool test_lexer (struct lexer_test* test) {
  bool should_expect = true;
  if (test->expect == NULL) should_expect = false;

  printf(WHITE "\n # " BLUE); printf(test->name);
  if (!should_expect) printf(WHITE " (time benchmark)");
  printf(WHITE "\n |  in: " RESET); printf(test->src);
  printf(WHITE "\n | ");
  struct timeval start, stop;
  gettimeofday(&start, NULL);
  struct lexer lexer = new_lexer(sdsnew(test->src));

  bool passes = true;
  char failmsg[1024] = "";
  usize idx = 0;
  if (should_expect) {
    while (test->expect[idx] != TT_EOF) {
      struct token next_token = lexer_next(&lexer);
      enum token_type next = next_token.token_type;
      if (test->expect[idx] != next) {
        passes = false;
        sprintf(failmsg, WHITE "Expected " BLUE "%s" WHITE " but got " BLUE "%s" WHITE " at index " BLUE "%lli." RESET, 
            get_token_type_data(test->expect[idx])->name,
            get_token_type_data(next)->name, idx);
        break;
      }
      ++idx;
    }
  } else {
    struct token next_token = lexer_next(&lexer);
    while (next_token.token_type != TT_EOF) {
      enum token_type next = next_token.token_type;
      next_token = lexer_next(&lexer);
    }
  }
  gettimeofday(&stop, NULL);

  if (passes) {
    printf(WHITE "\n : " GREEN "PASSES!");
    printf(WHITE "\n |   " RESET "Took " BLUE "%lu " WHITE "us!", (stop.tv_sec - start.tv_sec) * 1000000 + stop.tv_usec - start.tv_usec);
  } else {
    printf(WHITE "\n : " RED "fails :(");
    printf(WHITE "\n $   " RESET "%s", failmsg);
  }

  printf(RESET "\n");
  return passes;
}

void test_lexer_all () {
  u32 passed = 0;
  for (usize i = 0; i < LEXER_TESTS_LENGTH; ++i) {
    passed += (u32)test_lexer(&(LEXER_TESTS[i]));
  }
  printf(BLUE "\n tests passed" WHITE ": " RESET "%d" WHITE "/" RESET "%lld\n", passed, LEXER_TESTS_LENGTH);
}
