#pragma once

#include "lexer/token.h"
#include <stdbool.h>

struct lexer_test {
  char* name;
  char* src;
  enum token_type* expect;
};


bool test_lexer (struct lexer_test* test);
void test_lexer_all ();
