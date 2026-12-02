#include "lexer/token.h"
#include <stdio.h>
#include "alias.h"

struct token_type_data* get_token_type_data (enum token_type token_type) {
  return &(TOKEN_TYPE_TO_NAME[token_type]);
}

struct token new_token (enum token_type token_type, string span, u32 ln, u32 ch) {
  return (struct token){
    token_type,
    span,
    ln,
    ch
  };
}
