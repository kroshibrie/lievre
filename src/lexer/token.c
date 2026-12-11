#include "lexer/token.h"
#include <stdio.h>
#include "alias.h"
#include <stdlib.h>
#include <string.h>
#include "log.h"

#define min(a, b) (a < b) ? a : b;

char* span_sprint (struct span* span) {
  usize alloc = min(span->length, 32); // temporary because its trying to allocate a 200mb string
  char* buffer = malloc(alloc + 1);
  strncpy(buffer, span->ptr, alloc);
  buffer[alloc] = '\0';
  return buffer;
}

char* span_print (char* before, struct span* span) {
  char* sp = span_sprint(span);
  log_debug("%s <%s>", before, sp);
  free(sp);
}

struct token new_token (enum token_type token_type, struct span span, u32 ln, u32 ch) {
  return (struct token){
    token_type,
    span,
    ln,
    ch
  };
}

void token_print (struct token* token) {
  log_trace("%s(%.*s)",  get_token_type_data(token->token_type)->id, (u32)token->span.length, token->span.ptr);
}

