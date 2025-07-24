#include <stdio.h>
#include <string.h>

#include "../../shared/utils.h"

struct array_queue {
  byte *backing;
  size_t type_size;
  size_t capacity; // 'length' in the book
  size_t length;   // 'n' in the book
  size_t front;
};
