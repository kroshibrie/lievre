#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "alias.h"
#include "argparse.h"
#include "cli.h"

#include "tests/lexer-tests.h"

i32 main (i32 argc, const char** argv) {
  argparse_init(&argparse, options, usages, 0);
  argparse_describe(&argparse, short_desc, long_desc);

  argc = argparse_parse(&argparse, argc, argv);

  if (CLI_CREDITS) {
    printf(credits_desc);
    return 0;
  }

  if (CLI_TEST_LEXER) {
    test_lexer_all();
  }
}
