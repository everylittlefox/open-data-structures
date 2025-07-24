#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../shared/utils.h"

// works like a circular queue
struct array_queue {
  byte *backing;
  size_t type_size;
  size_t capacity; // 'length' in the book
  size_t length;   // 'n' in the book
  size_t front;    // 'j' in the book
};

struct result array_queue_init(size_t type_size);
struct result array_queue_remove(struct array_queue *queue);

enum result_status array_queue_add(struct array_queue *queue, void *x);
enum result_status array_queue_resize(struct array_queue *queue);

void array_queue_print(struct array_queue *queue, char *sep,
                       void print_elem(void *elem));

int main(int argc, char *argv[argc + 1]) {
  struct result init_queue = array_queue_init(sizeof(int));
  struct array_queue queue;

  if (result_unwrap(&init_queue, &queue) == FAILURE) {
    return EXIT_FAILURE;
  }

  for (size_t i = 1; i < 10; i++) {
    array_queue_add(&queue, &i);
    array_queue_print(&queue, ", ", print_int);
  }

  size_t n = queue.length;
  for (size_t i = 0; i < n; i++) {
    struct result rem_res = array_queue_remove(&queue);
    int removed;
    result_unwrap(&rem_res, &removed);
    printf("removed: %d\n", removed);
  }

  array_queue_print(&queue, ", ", print_int);
  struct result r = array_queue_remove(&queue);
  printf("success: %d\n", r.status == SUCCESS);
}

struct result array_queue_init(size_t type_size) {
  struct result result = {.status = FAILURE, .value = NULL};
  struct array_queue *value = malloc(sizeof(struct array_queue));

  if (value != NULL) {
    byte *backing = malloc(type_size);

    if (backing != NULL) {
      result.status = SUCCESS;
      *value = (struct array_queue){.backing = backing,
                                    .capacity = 1,
                                    .length = 0,
                                    .front = 0,
                                    .type_size = type_size};
      result.value = value;
      result.value_size = sizeof(struct array_queue);
    } else {
      value = NULL;
    }
  }

  return result;
}

enum result_status array_queue_add(struct array_queue *queue, void *x) {
  if (queue->length + 1 > queue->capacity) {
    if (array_queue_resize(queue) == FAILURE)
      return FAILURE;
  }

  size_t i = (queue->front + queue->length) % queue->capacity;
  // add x to backing array at index i
  memcpy(queue->backing + (i * queue->type_size), x, queue->type_size);

  queue->length++;
  return SUCCESS;
}

struct result array_queue_remove(struct array_queue *queue) {
  struct result result = {.status = FAILURE, .value = NULL};

  if (queue->length > 0) {
    result.value = malloc(queue->type_size);

    if (result.value != NULL) {
      memcpy(result.value, queue->backing + (queue->front * queue->type_size),
             queue->type_size);
      result.value_size = queue->type_size;
      result.status = SUCCESS;
      queue->length--;
      queue->front++;

      if (queue->capacity >= 3 * queue->length)
        array_queue_resize(queue);
    }
  }

  return result;
}

enum result_status array_queue_resize(struct array_queue *queue) {
  byte *new_backing = malloc(MAX(1, queue->length * 2) * queue->type_size);

  if (new_backing == NULL)
    return FAILURE;

  for (size_t i = 0; i < queue->length; i++) {
    size_t j = (queue->front + i) % queue->capacity;
    memcpy(new_backing + i * queue->type_size,
           queue->backing + j * queue->type_size, queue->type_size);
  }

  free(queue->backing);
  queue->backing = new_backing;
  queue->capacity = queue->length * 2;
  queue->front = 0;

  return SUCCESS;
}

void array_queue_print(struct array_queue *queue, char *sep,
                       void print_elem(void *elem)) {
  printf("array_queue([");

  for (size_t i = 0; i < queue->length; i++) {
    if (i > 0)
      printf("%s", sep);

    size_t j = (queue->front + i) % queue->capacity;
    print_elem(queue->backing + j * queue->type_size);
  }

  printf("])\n");
}
