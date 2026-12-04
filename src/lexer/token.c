#include "lexer/token.h"
#include <stdio.h>
#include "alias.h"

struct token new_token (enum token_type token_type, struct span span, u32 ln, u32 ch) {
  return (struct token){
    token_type,
    span,
    ln,
    ch
  };
}

void token_print (struct token* token) {
  printf("%s(%.*s)",  get_token_type_data(token->token_type)->id, (u32)token->span.length, token->span.ptr);
}
