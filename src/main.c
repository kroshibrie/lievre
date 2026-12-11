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
#include "read.h"

#include "parser/ast.h"
#include "parser/rec_descent/rec_descent.h"
#include "parser/parser.h"
#include "parser/scope.h"

#include "tests/lexer-tests.h"

#include "log.h"

extern struct argparse_option options[];

extern const char* const usages[];
extern char* short_desc;
extern char* long_desc;
extern char* credits_desc;
extern char* version_desc;

// positional
extern char* CLI_PATH;

// general
extern bool CLI_VERBOSE;
extern bool CLI_VERSION;
extern bool CLI_CREDITS;

// parsing
extern char* CLI_PARSER;
extern bool CLI_PRINT_AST;

// compilation
extern bool CLI_PREPROCESS;
extern bool CLI_COMPILE;
extern bool CLI_ASSEMBLE;
extern char* CLI_OUTPUT;

// intermediate
extern bool CLI_SAVE_INTERMEDIATE;

// tests
extern bool CLI_TEST_LEXER;
extern bool CLI_TEST_AST;
extern bool CLI_TEST_PARSER;

i32 main (i32 argc, const char** argv) {
  // log_set_level(4);
  struct argparse argparse;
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
    struct ast* tung = AST_NEW(AST_LHS, EOF_TOK);
    ast_print(tung);
    printf("\n");

    struct ast* tung2 = AST_NEW(AST_NULL_STMT, '\0');
    ast_print(tung2);
    printf("\n");

    printf("%i\n", ast_is_one_of(tung2, AST_SG_EXPRESSION));
    printf("%i\n", ast_is_one_of(tung, AST_SG_EXPRESSION));
    ast_free(tung2);
    ast_free(tung);

    log_info("creating tung 3:");
    struct ast* tung3 = AST_NEW(
      AST_POINTER_TYPE,
      AST_NEW(
        AST_POINTER_TYPE,
        AST_NEW(
          AST_TYPE,
          EOF_TOK
        )
      )
    );

    ast_free(tung3);
    return 0;
  }

  if (CLI_TEST_PARSER) {
    // {
    //   string source = sdsnew("int main ( int argc, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k, int l, int m ) { }");
    //   struct parser* rd_parser = (struct parser*)rec_descent_new(source);
    //   struct span test_span = (struct span){source, 3};
    //   struct symbol test_symbol = symbol_new(&test_span, ST_BUILTIN, SS_GLOBAL, NULL);
    //   scope_insert(rd_parser->global_scope, test_symbol);
    //   rd_parser->parse(rd_parser);
    // }

    // {
    //   string source = sdsnew("void main ( u0 a, bool b, u1 c, char d, i8 e, byte f, u8 g ) { }");
    //   struct parser* rd_parser = (struct parser*)rec_descent_new(source);
    //   rd_parser->parse(rd_parser);
    // }

    {
      string source = read_file("liev/sample.liev");
      printf("source: %s\n", source);
      struct parser* rd_parser = (struct parser*)rec_descent_new(source);
      rd_parser->parse(rd_parser);
    }
    return 0;
  }

  if (argc == 0) {
    argparse_usage(&argparse);
    return 1;
  }
}
