/* Stack (array implementation): last-in, first-out.
 * push/pop/peek are O(1); storage is O(capacity). The caller owns the stack.
 * This example reports overflow/underflow instead of reading invalid memory.
 */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define STACK_CAPACITY 5

typedef struct {
    int items[STACK_CAPACITY];
    size_t size;
} Stack;

static void stack_init(Stack *stack) { stack->size = 0; }

static bool stack_push(Stack *stack, int value) {
    if (stack == NULL || stack->size == STACK_CAPACITY) return false;
    stack->items[stack->size++] = value;
    return true;
}

static bool stack_pop(Stack *stack, int *removed) {
    if (stack == NULL || removed == NULL || stack->size == 0) return false;
    *removed = stack->items[--stack->size];
    return true;
}

static bool stack_peek(const Stack *stack, int *top) {
    if (stack == NULL || top == NULL || stack->size == 0) return false;
    *top = stack->items[stack->size - 1];
    return true;
}

int main(void) {
    Stack stack;
    int value = 0;
    stack_init(&stack);
    assert(!stack_pop(&stack, &value));             /* empty stack */
    assert(stack_push(&stack, 10));
    assert(stack_push(&stack, 20));
    assert(stack_push(&stack, 30));
    assert(stack_peek(&stack, &value) && value == 30);
    assert(stack_pop(&stack, &value) && value == 30);
    assert(stack_pop(&stack, &value) && value == 20);
    assert(stack_pop(&stack, &value) && value == 10);
    assert(!stack_pop(&stack, &value));
    for (int i = 0; i < STACK_CAPACITY; ++i) assert(stack_push(&stack, i));
    assert(!stack_push(&stack, 99));                /* full stack */
    puts("Stack tests passed. Top-to-bottom order is LIFO.");
    return 0;
}
