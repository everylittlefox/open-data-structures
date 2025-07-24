#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <stdlib.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef uint8_t byte;
enum result_status { SUCCESS, FAILURE };

struct result {
  enum result_status status;
  void *value;
  size_t value_size;
};

enum result_status result_unwrap(struct result *result, void *out);

void print_int(void* elem);

#endif
