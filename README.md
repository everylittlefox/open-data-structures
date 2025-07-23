# open data structures

## notes

- a deque is a generalisation of the LIFO and FIFO queue strategies

## exercises

### chapter 1

- 1.2: a possible solution would be to push() positives to the stack. at the occurence of a negative, pop() once. if you attempt to pop() from an empty stack, the sequence is invalid
- 1.3: push() openings. when a closing is encountered, pop(). if at the end of the string, the stack is not empty, the string is not matched.
- 1.4: one way would be to enqueue() pop()'d items until the stack is empty, then push() remove()'d items.
- 1.5: have the value of the USet be a linkedlist. if there's a collision, update the 'next' of the value of the colliding key to point to the incoming value. for find_all, follow 'next' pointers until NULL is encountered.
