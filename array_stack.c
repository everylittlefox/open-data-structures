#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef uint8_t byte;

struct array_stack {
  byte *backing;
  size_t capacity; // this is 'length' in the book
  size_t length;   // this is 'n' in the book
  size_t type_size;
};

enum op_status { SUCCESS, FAILURE };

struct array_stack_result {
  enum op_status status;
  void *value;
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
enum op_status array_stack_resize(struct array_stack *as);
enum op_status array_stack_add(struct array_stack *as, size_t i, void *x);

int main(int argc, char *argv[argc + 1]) {
  struct array_stack_result init_result = array_stack_init(sizeof(int));

  if (init_result.status == FAILURE) {
    return EXIT_FAILURE;
  }

  struct array_stack *int_array = init_result.value;
  int one = 1890;
  array_stack_add(int_array, 0, &one);
  int* gotten = array_stack_get(int_array, 0).value;

  printf("add: %d, got: %d\n", one, *gotten);
}

struct array_stack_result array_stack_init(size_t type_size) {
  struct array_stack *result = malloc(sizeof(struct array_stack));
  enum op_status status = FAILURE;

  if (result != NULL) {
    byte *backing = malloc(type_size);

    if (backing != NULL) {
      status = SUCCESS;
      *result = (struct array_stack){.backing = backing,
                                     .capacity = 1,
                                     .length = 0,
                                     .type_size = type_size};
    } else {
      result = NULL;
    }
  }

  return (struct array_stack_result){.status = status, .value = result};
}

enum op_status array_stack_add(struct array_stack *as, size_t i, void *x) {

  if (as->length == as->capacity) {
    if (array_stack_resize(as) == FAILURE)
      return FAILURE;
  }

  // shift values to the right
  while (i < as->length) {
    byte *left = as->backing + (i * as->type_size);
    byte *right = as->backing + ((i + 1) * as->type_size);
    memcpy(right, left, as->type_size);
    i++;
  }

  // insert x into as
  memcpy(as->backing + i * as->type_size, x, as->type_size);
  as->length++;
  return SUCCESS;
}

struct array_stack_result array_stack_get(struct array_stack *as, size_t i) {
  enum op_status status = FAILURE;
  byte *value = NULL;

  if (i < as->length) {
    value = malloc(as->type_size);

    if (value != NULL) {
      status = SUCCESS;
      memcpy(value, as->backing + i * as->type_size, as->type_size);
    }
  }

  return (struct array_stack_result){.status = status, .value = value};
}

enum op_status array_stack_resize(struct array_stack *as) {
  byte* new_backing = malloc(MAX(1, as->length * 2) * as->type_size);

  if (new_backing == NULL) return FAILURE;

  memcpy(new_backing, as->backing, as->length * as->type_size);
  free(as->backing);
  as->backing = new_backing;
  as->capacity = as->length * 2;

  return SUCCESS;
}
