#include <string.h>
#include <stdio.h>
#include "utils.h"

enum result_status result_unwrap(struct result *result, void *out) {
  if (result->status == SUCCESS && result->value_size > 0) {
    memcpy(out, result->value, result->value_size);

    free(result->value);
    result->value = NULL;
    result->value_size = 0;

    return SUCCESS;
  }

  return FAILURE;
}

void print_int(void *elem) {
  int *e = elem;

  printf("%d", *e);
}
