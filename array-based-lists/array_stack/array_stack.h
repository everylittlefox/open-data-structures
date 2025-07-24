#ifndef ARRAY_STACK_H
#define ARRAY_STACK_H

#include "../../shared/utils.h"

struct array_stack {
  byte *backing;
  size_t capacity; // this is 'length' in the book
  size_t length;   // this is 'n' in the book
  size_t type_size;
};

// start with a capacity of 1
struct result array_stack_init(size_t type_size);
struct result array_stack_get(struct array_stack *as, size_t i);
struct result array_stack_set(struct array_stack *as, size_t i, void *x);
struct result array_stack_remove(struct array_stack *as, size_t i);

// does growth and shrink of the backing array
// - shrink when capacity >= 3 * length
// - else expand
// - in both cases, capacity becomes max(1,2*length)
enum result_status array_stack_resize(struct array_stack *as);
enum result_status array_stack_add(struct array_stack *as, size_t i, void *x);

void array_stack_print(struct array_stack *as, char *sep,
                       void print_elem(void *elem));
#endif
