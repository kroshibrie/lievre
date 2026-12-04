#pragma once

// cli.h :
//
// a bunch of definitions regarding the command line
// interface (cli), like the options, credits menu,
// etc.
//
// did you know despite GUI meaning Graphical User
// Interface and TUI meaning Terminal User Interface,
// CLI tecnically means Command Line *Interpreter*?
//
// :shooting_star: the more you know

#include "argparse.h"
#include "alias.h"
#include "info.h"

#define CR_HEADER(text, subtext, link) "" \
WHITE "\n\n #" BLUE " " text RESET " (" subtext ")" \
WHITE "\n :   (" link ")"

#define CR_HEADER_SUB(text, subtext, link) "" \
WHITE "\n\n #" BLUE " " text RESET " (" subtext ")" \
WHITE "\n :   (" link ")" \
WHITE "\n |"

#define CR_HEADER_TXT(text) "" \
WHITE "\n |" RESET "   " text




const char* const usages[] = {
  "evre [files] [options] [[--] args]",
  "evre [files] [options]",
  "evre [files]",
  "evre [options]",
  NULL,
};

char* short_desc = ""

GREEN "\n\nliev" RESET "'s companion compiler."

WHITE "\n\n\n ! " RESET "options marked with " RED "* " RESET "can output errors for valid inputs as they change core system functionality for potentially less capable alternatives."

"";

char* long_desc = "";

char* credits_desc = ""
WHITE "\n--==" RESET "==+=====+==" WHITE "==--"
BLUE           "\n  libraries used:"
WHITE "\n--==" RESET "==+=====+==" WHITE "==--"

ITALIC WHITE "\n\n(all licenses can be found in the lib/ folder)"

CR_HEADER("argparse", "MIT license", "https://github.com/cofyc/argparse")

CR_HEADER("simple dynamic strings", "BSD-2 license", "https://github.com/antirez/sds")

CR_HEADER_SUB("stb data structures", "public domain / unlicense", "https://github.com/nothings/stb")
CR_HEADER_TXT("you know i always thought stb meant like standard library b")
CR_HEADER_TXT("like std is standard so standard b is stb like an alternative")
CR_HEADER_TXT("standard library you can use i dont know im sorry")

CR_HEADER("log.c", "MIT license", "https://github.com/rxi/log.c/blob/master/src/log.h")

NEWLINE NEWLINE
WHITE "\n--==" RESET "==+==================+==" WHITE "==--"
BLUE           "\n  cool compiler related stuff:"
WHITE "\n--==" RESET "==+==================+==" WHITE "==--"

CR_HEADER("crafting interpreters", "Robert Nystrom", "https://craftinginterpreters.com/")

CR_HEADER("bison", "the gnu project", "https://www.gnu.org/software/bison/")

CR_HEADER("the llvm compiler infrastructure project", "a lot of people", "https://llvm.org/")

CR_HEADER_SUB("keleshev dot com", "Vladimir Keleshev", "https://keleshev.com/")
CR_HEADER_TXT("really cool blog posts about several stages of compilation")

NEWLINE NEWLINE
WHITE "\n--==" RESET "==+====================+==" WHITE "==--"
BLUE           "\n  cool language implementations:"
WHITE "\n--==" RESET "==+====================+==" WHITE "==--"

CR_HEADER_SUB("spwn", "Spu7Nix", "https://github.com/Spu7Nix/SPWN-language")
CR_HEADER_TXT("not strictly compiler related but it's a good and simple")
CR_HEADER_TXT("implementation of language fundamentals and an esoteric")
CR_HEADER_TXT("compilation target")

CR_HEADER_SUB("b", "tsoding", "https://github.com/bext-lang/b")
CR_HEADER_TXT("its b")

RESET NEWLINE NEWLINE;

char* version_desc = ""

BLUE "evre" RESET " " EVRE_VERSION WHITE " " EVRE_TITLE " (" EVRE_SUBTITLE ")"
WHITE "\n\n $ created by " BLUE AUTHOR_NAME WHITE " (" RESET AUTHOR_UNAME WHITE ")"

RESET NEWLINE NEWLINE;

// positional
char* CLI_PATH = NULL;

// general
bool CLI_VERBOSE = false;
bool CLI_VERSION = false;
bool CLI_CREDITS = false;

// parsing
char* CLI_PARSER = "lalr";
bool CLI_PRINT_AST = false;

// compilation
bool CLI_PREPROCESS = false;
bool CLI_COMPILE = false;
bool CLI_ASSEMBLE = false;
char* CLI_OUTPUT = NULL;

// intermediate
bool CLI_SAVE_INTERMEDIATE = false;

// tests
bool CLI_TEST_LEXER = false;
bool CLI_TEST_AST = false;
bool CLI_TEST_PARSER = false;

struct argparse_option options[] = {
  OPT_GROUP("general"),
  OPT_HELP(),
  OPT_BOOLEAN('v', "verbose", &CLI_VERBOSE, "Show verbose output", NULL, 0, 0, false),
  OPT_BOOLEAN('V', "version", &CLI_VERSION, "show evre version", NULL, 0, 0, false),
  OPT_BOOLEAN(0,   "credits", &CLI_CREDITS, "show resources/libraries used", NULL, 0, 0, false),

  OPT_GROUP("parsing"),
  OPT_STRING(0,  "parser",    &CLI_PARSER,    "*which parser to use [rd | sr]", NULL, 0, 0, true),
  OPT_BOOLEAN(0, "print-ast", &CLI_PRINT_AST, "print abstract syntax tree and quit", NULL, 0, 0, false),

  OPT_GROUP("compilation"),
  OPT_BOOLEAN('P', "preprocess", &CLI_PREPROCESS, "preprocess only; do not compile", NULL, 0, 0, false),
  OPT_BOOLEAN('C', "compile",    &CLI_COMPILE, "compile only; do not assemble or link", NULL, 0, 0, false),
  OPT_BOOLEAN('A', "assemble",   &CLI_ASSEMBLE, "compile and assemble, but do not link", NULL, 0, 0, false),
  OPT_FILE(   'o', "output",      &CLI_OUTPUT, "output to file", NULL, 0, 0, false),

  OPT_GROUP("intermediate"),
  OPT_BOOLEAN(0, "save-intermediate", &CLI_SAVE_INTERMEDIATE, "save intermediate files", NULL, 0, 0, false),

  OPT_GROUP("tests"),
  OPT_BOOLEAN(0, "test-lexer", &CLI_TEST_LEXER, "test lexer on built-in cases", NULL, 0, 0, false),
  OPT_BOOLEAN(0, "test-ast", &CLI_TEST_AST, "test the ast on built-in cases", NULL, 0, 0, false),
  OPT_BOOLEAN(0, "test-parser", &CLI_TEST_PARSER, "test parser on built-in cases", NULL, 0, 0, false),

  OPT_END(),
};

struct argparse argparse;
