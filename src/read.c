#include <stdlib.h>
#include <stdio.h>
#include "alias.h"

string read_file (char* filename) {
  char* buffer = NULL;
  usize length;
  FILE* f = fopen(filename, "rb");

  if (f) {
    fseek(f, 0, SEEK_END);
    length = ftell(f);
    fseek(f, 0, SEEK_SET);
    buffer = malloc(length + 1);
    if (buffer) {
      fread(buffer, 1, length, f);
    }
    fclose(f);
    buffer[length] = '\0';
  }

  return sdsnew(buffer);
}
