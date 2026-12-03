#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#include "alias.h"
#include "argparse.h"
#include "cli.h"

#include "parser/ast.h"

#include "tests/lexer-tests.h"

i32 main (i32 argc, const char** argv) {
  argparse_init(&argparse, options, usages, 0);
  argparse_describe(&argparse, short_desc, long_desc);

  argc = argparse_parse(&argparse, argc, argv);

  if (CLI_VERSION) {
    printf(version_desc);
    srand(time(NULL));
    if (rand() % 10 == 0) {
      printf("thank you for using evre" MAGENTA " <3\n\n" RESET);
    }
    return 0;
  }

  if (CLI_CREDITS) {
    printf(credits_desc);
    return 0;
  }

  if (CLI_TEST_LEXER) {
    test_lexer_all();
    return 0;
  }

  if (CLI_TEST_AST) {
    struct ast* tung = AST_NEW(AST_LHS, new_token(TT_EOF, "", 0, 0));
    ast_print(tung);
    printf("\n");
    return 0;
  }

  if (argc == 0) {
    argparse_usage(&argparse);
    return 1;
  }
}
