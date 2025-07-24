#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "array_stack.h"

void int_print(void *elem) {
  int *e = elem;

  printf("%d", *e);
}

int main(int argc, char *argv[argc + 1]) {
  struct array_stack_result init_result = array_stack_init(sizeof(int));
  struct array_stack int_array;

  if (array_stack_result_unwrap(&init_result, &int_array) == FAILURE) {
    return EXIT_FAILURE;
  }

  for (size_t i = 0; i < 5; i++) {
    array_stack_add(&int_array, int_array.length, &i);
  }

  // test insertion at even indices
  int ins = 99;
  for (size_t i = 0; i < 5; i++) {
    if (i % 2 == 0) {
      array_stack_add(&int_array, i, &ins);
      array_stack_print(&int_array, ", ", int_print);
    }
  }

  for (size_t i = 0; i < 5; i++) {
    struct array_stack_result pop_res =
        array_stack_remove(&int_array, int_array.length - 1);
    int popped;
    array_stack_result_unwrap(&pop_res, &popped);
    printf("pop: %d\n", popped);
  }

  for (size_t i = 0; i < int_array.length; i++) {
    struct array_stack_result get_res = array_stack_get(&int_array, i);
    int gotten;
    array_stack_result_unwrap(&get_res, &gotten);
    printf("i: %zu, val: %d\n", i, gotten);
  }
}

struct array_stack_result array_stack_init(size_t type_size) {
  struct array_stack_result result = {.value = NULL, .status = FAILURE};
  struct array_stack *value = malloc(sizeof(struct array_stack));

  if (value != NULL) {
    byte *backing = malloc(type_size);

    if (backing != NULL) {
      result.status = SUCCESS;
      *value = (struct array_stack){.backing = backing,
                                    .capacity = 1,
                                    .length = 0,
                                    .type_size = type_size};
      result.value = value;
      result.value_size = sizeof(struct array_stack);
    } else {
      value = NULL;
    }
  }

  return result;
}

enum result_status array_stack_add(struct array_stack *as, size_t i, void *x) {
  if (as->length == as->capacity) {
    if (array_stack_resize(as) == FAILURE)
      return FAILURE;
  }

  // shift values to the right
  memmove(as->backing + (i + 1) * as->type_size,
          as->backing + i * as->type_size, (as->length - i) * as->type_size);

  // insert x into as
  memcpy(as->backing + i * as->type_size, x, as->type_size);
  as->length++;
  return SUCCESS;
}

struct array_stack_result array_stack_remove(struct array_stack *as, size_t i) {
  struct array_stack_result result = array_stack_get(as, i);

  if (result.status == SUCCESS) {
    // shift values to the left
    memmove(as->backing + i * as->type_size,
            as->backing + (i + 1) * as->type_size,
            (as->length - i - 1) * as->type_size);

    as->length--;
    if (as->capacity >= 3 * as->length)
      array_stack_resize(as);
  }

  return result;
}

struct array_stack_result array_stack_get(struct array_stack *as, size_t i) {
  struct array_stack_result result = {.status = FAILURE, .value = NULL};

  if (i < as->length) {
    result.value = malloc(as->type_size);

    if (result.value != NULL) {
      result.status = SUCCESS;
      memcpy(result.value, as->backing + i * as->type_size, as->type_size);
      result.value_size = as->type_size;
    }
  }

  return result;
}

struct array_stack_result array_stack_set(struct array_stack *as, size_t i,
                                          void *x) {
  struct array_stack_result result = array_stack_get(as, i);

  if (result.status == SUCCESS) {
    memcpy(as->backing + i * as->type_size, x, as->type_size);
  }

  return result;
}

enum result_status array_stack_resize(struct array_stack *as) {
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

enum result_status array_stack_result_unwrap(struct array_stack_result *result,
                                             void *out) {
  if (result->status == SUCCESS && result->value_size > 0) {
    memcpy(out, result->value, result->value_size);

    free(result->value);
    result->value = NULL;
    result->value_size = 0;

    return SUCCESS;
  }

  return FAILURE;
}
