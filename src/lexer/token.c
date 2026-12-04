#include "lexer/token.h"
#include <stdio.h>
#include "alias.h"

struct token new_token (enum token_type token_type, char* span, usize length, u32 ln, u32 ch) {
  return (struct token){
    token_type,
    span,
    length,
    ln,
    ch
  };
}

void token_print (struct token* token) {
  printf("%s(%.*s)",  get_token_type_data(token->token_type)->id, (u32)token->length, token->span);
}
