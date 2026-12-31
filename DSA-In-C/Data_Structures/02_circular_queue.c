/* Circular queue: first-in, first-out without shifting array elements.
 * enqueue/dequeue/peek are O(1); storage is O(capacity).
 * head identifies the next item to remove; count distinguishes full from empty.
 */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define QUEUE_CAPACITY 5

typedef struct {
    int items[QUEUE_CAPACITY];
    size_t head;
    size_t count;
} Queue;

static void queue_init(Queue *queue) {
    queue->head = 0;
    queue->count = 0;
}

static bool enqueue(Queue *queue, int value) {
    if (queue == NULL || queue->count == QUEUE_CAPACITY) return false;
    size_t tail = (queue->head + queue->count) % QUEUE_CAPACITY;
    queue->items[tail] = value;
    ++queue->count;
    return true;
}

static bool dequeue(Queue *queue, int *removed) {
    if (queue == NULL || removed == NULL || queue->count == 0) return false;
    *removed = queue->items[queue->head];
    queue->head = (queue->head + 1) % QUEUE_CAPACITY;
    --queue->count;
    return true;
}

static bool queue_peek(const Queue *queue, int *front) {
    if (queue == NULL || front == NULL || queue->count == 0) return false;
    *front = queue->items[queue->head];
    return true;
}

int main(void) {
    Queue queue;
    int value = 0;
    queue_init(&queue);
    assert(!dequeue(&queue, &value));
    for (int i = 1; i <= QUEUE_CAPACITY; ++i) assert(enqueue(&queue, i));
    assert(!enqueue(&queue, 6));
    assert(dequeue(&queue, &value) && value == 1);
    assert(dequeue(&queue, &value) && value == 2);
    assert(enqueue(&queue, 6));                     /* wraps to array index 0 */
    assert(enqueue(&queue, 7));
    assert(queue_peek(&queue, &value) && value == 3);
    for (int expected = 3; expected <= 7; ++expected)
        assert(dequeue(&queue, &value) && value == expected);
    assert(!dequeue(&queue, &value));
    puts("Circular queue tests passed. Removal order is FIFO.");
    return 0;
}
