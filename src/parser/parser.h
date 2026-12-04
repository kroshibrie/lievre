#include "ast.h"

struct parser {
  struct ast* (*parse) (struct parser* parser, string src);
  void (*destroy) (struct parser* parser);
};
