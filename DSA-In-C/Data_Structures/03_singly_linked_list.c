/* Singly linked list: each node points to the next node.
 * Insert-at-head and delete-first-match are O(1) and O(n), respectively.
 * Traversal/search are O(n); storage is O(n). Always free every allocated node.
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

static bool push_front(Node **head, int value) {
    if (head == NULL) return false;
    Node *node = malloc(sizeof *node);
    if (node == NULL) return false;
    node->value = value;
    node->next = *head;
    *head = node;
    return true;
}

static bool remove_first(Node **head, int target) {
    if (head == NULL) return false;
    Node **link = head;
    while (*link != NULL && (*link)->value != target) link = &(*link)->next;
    if (*link == NULL) return false;
    Node *removed = *link;
    *link = removed->next;
    free(removed);
    return true;
}

static size_t list_length(const Node *head) {
    size_t length = 0;
    for (const Node *node = head; node != NULL; node = node->next) ++length;
    return length;
}

static void free_list(Node **head) {
    if (head == NULL) return;
    while (*head != NULL) {
        Node *next = (*head)->next;
        free(*head);
        *head = next;
    }
}

int main(void) {
    Node *head = NULL;
    assert(push_front(&head, 10));
    assert(push_front(&head, 20));
    assert(push_front(&head, 30));                  /* list: 30 -> 20 -> 10 */
    assert(list_length(head) == 3);
    assert(remove_first(&head, 20));
    assert(!remove_first(&head, 99));
    assert(list_length(head) == 2);
    assert(head->value == 30 && head->next->value == 10);
    free_list(&head);
    assert(head == NULL);
    puts("Singly linked-list tests passed.");
    return 0;
}
