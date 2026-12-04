#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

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
    struct ast* tung = AST_NEW(AST_LHS, new_token(TT_EOF, NULL, 0, 0, 0));
    ast_print(tung);
    printf("\n");

    struct ast* tung2 = AST_NEW(AST_NULL_STMT, '\0');
    ast_print(tung2);
    printf("\n");

    printf("%i\n", ast_is_one_of(tung2, AST_SG_EXPRESSION));
    printf("%i\n", ast_is_one_of(tung, AST_SG_EXPRESSION));
    ast_free(tung2);
    ast_free(tung);

    printf("\n\ncreating tung 3:\n");
    struct ast* tung3 = AST_NEW(
      AST_POINTER_TYPE,
      AST_NEW(
        AST_POINTER_TYPE,
        AST_NEW(AST_TYPE, new_token(TT_Type, "type", 4, 0, 0))
      )
    );

    ast_free(tung3);
    return 0;
  }

  if (argc == 0) {
    argparse_usage(&argparse);
    return 1;
  }
}
