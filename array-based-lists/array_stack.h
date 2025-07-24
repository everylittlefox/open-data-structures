#ifndef ARRAY_STACK_H
#define ARRAY_STACK_H

#include <stdint.h>
#include <stdlib.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef uint8_t byte;

struct array_stack {
  byte *backing;
  size_t capacity; // this is 'length' in the book
  size_t length;   // this is 'n' in the book
  size_t type_size;
};

enum result_status { SUCCESS, FAILURE };

struct array_stack_result {
  enum result_status status;
  void *value;
  size_t value_size;
};

// start with a capacity of 1
struct array_stack_result array_stack_init(size_t type_size);
struct array_stack_result array_stack_get(struct array_stack *as, size_t i);
struct array_stack_result array_stack_set(struct array_stack *as, size_t i,
                                          void *x);
struct array_stack_result array_stack_remove(struct array_stack *as, size_t i);

// does growth and shrink of the backing array
// - shrink when capacity >= 3 * length
// - else expand
// - in both cases, capacity becomes max(1,2*length)
enum result_status array_stack_resize(struct array_stack *as);
enum result_status array_stack_add(struct array_stack *as, size_t i, void *x);

void array_stack_print(struct array_stack *as, char *sep,
                       void print_elem(void *elem));

enum result_status array_stack_result_unwrap(struct array_stack_result *result,
                                             void *out);
#endif
