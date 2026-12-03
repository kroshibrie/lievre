#include "lexer/token.h"
#include <stdio.h>
#include "alias.h"

struct token new_token (enum token_type token_type, string span, u32 ln, u32 ch) {
  // printf("token %s\t(%s)\n", span, get_token_type_data(token_type)->id);
  return (struct token){
    token_type,
    span,
    ln,
    ch
  };
}
