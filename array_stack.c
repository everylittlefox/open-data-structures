#include <stddef.h>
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

void array_stack_print(struct array_stack *as, char *sep,
                       void print_elem(void *elem));

void int_print(void *elem) {
  int *e = elem;

  printf("%d", *e);
}

int main(int argc, char *argv[argc + 1]) {
  struct array_stack_result init_result = array_stack_init(sizeof(int));

  if (init_result.status == FAILURE) {
    return EXIT_FAILURE;
  }

  struct array_stack *int_array = init_result.value;

  for (size_t i = 0; i < 5; i++) {
    array_stack_add(int_array, int_array->length, &i);
  }

  // test insertion at even indices
  int ins = 99;
  for (size_t i = 0; i < 5; i++) {
    if (i % 2 == 0) {
      array_stack_add(int_array, i, &ins);
      array_stack_print(int_array, ", ", int_print);
    }
  }

  struct array_stack_result pop_res = array_stack_remove(int_array, 4);
  int *val = pop_res.value;

  printf("pop: %d\n", *val);

  for (size_t i = 0; i < int_array->length; i++) {
    int *gotten = array_stack_get(int_array, i).value;
    printf("i: %zu, val: %d\n", i, *gotten);
  }

  *val = *val + 50;
  array_stack_set(int_array, 1, val);
  array_stack_print(int_array, ", ", int_print);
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
  size_t j = as->length - 1;
  while (j >= i && j < as->length) {
    byte *left = as->backing + (j * as->type_size);
    byte *right = as->backing + ((j + 1) * as->type_size);
    memcpy(right, left, as->type_size);
    j--;
  }

  // insert x into as
  memcpy(as->backing + i * as->type_size, x, as->type_size);
  as->length++;
  return SUCCESS;
}

struct array_stack_result array_stack_remove(struct array_stack *as, size_t i) {
  struct array_stack_result result = {.status = FAILURE, .value = NULL};

  if (i < as->length && as->length > 0) {
    result.value = malloc(as->type_size);

    if (result.value != NULL) {
      // copy value to be removed to result
      memcpy(result.value, as->backing + i * as->type_size, as->type_size);

      // shift values to the left
      size_t j = i + 1;
      while (j < as->length) {
        byte *left = as->backing + ((j - 1) * as->type_size);
        byte *right = as->backing + (j * as->type_size);
        memcpy(left, right, as->type_size);
        j++;
      }

      as->length--;
      if (as->capacity >= 3 * as->length)
        array_stack_resize(as);
      // operation still considered a success when resize fails
      result.status = SUCCESS;
    }
  }

  return result;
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

struct array_stack_result array_stack_set(struct array_stack *as, size_t i,
                                          void *x) {
  struct array_stack_result result = array_stack_get(as, i);

  if (result.status == SUCCESS) {
    memcpy(as->backing + i * as->type_size, x, as->type_size);
  }

  return result;
}

enum op_status array_stack_resize(struct array_stack *as) {
  byte *new_backing = malloc(MAX(1, as->length * 2) * as->type_size);

  if (new_backing == NULL)
    return FAILURE;

  memcpy(new_backing, as->backing, as->length * as->type_size);
  free(as->backing);
  as->backing = new_backing;
  as->capacity = as->length * 2;

  return SUCCESS;
}

void array_stack_print(struct array_stack *as, char *sep,
                       void print_elem(void *elem)) {
  printf("[");

  for (size_t i = 0; i < as->length; i++) {
    if (i > 0)
      printf("%s", sep);

    print_elem(as->backing + i * as->type_size);
  }

  printf("]\n");
}
