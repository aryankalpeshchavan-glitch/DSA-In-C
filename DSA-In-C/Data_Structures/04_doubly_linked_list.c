/* Doubly linked list: every node stores both next and previous links.
 * Insert-at-head and remove-by-value are O(1) and O(n); traversal is O(n).
 * Keeping both directions consistent is essential when deleting a middle node.
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *previous;
    struct Node *next;
} Node;

static bool push_front(Node **head, int value) {
    if (head == NULL) return false;
    Node *node = malloc(sizeof *node);
    if (node == NULL) return false;
    node->value = value;
    node->previous = NULL;
    node->next = *head;
    if (*head != NULL) (*head)->previous = node;
    *head = node;
    return true;
}

static bool remove_value(Node **head, int target) {
    if (head == NULL) return false;
    Node *node = *head;
    while (node != NULL && node->value != target) node = node->next;
    if (node == NULL) return false;
    if (node->previous != NULL) node->previous->next = node->next;
    else *head = node->next;
    if (node->next != NULL) node->next->previous = node->previous;
    free(node);
    return true;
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
    assert(push_front(&head, 30));                  /* 30 <-> 20 <-> 10 */
    assert(head->next->previous == head);
    assert(head->next->next->previous == head->next);
    assert(remove_value(&head, 20));                 /* unlink middle node */
    assert(head->next->value == 10 && head->next->previous == head);
    assert(remove_value(&head, 30));                 /* update head */
    assert(head->value == 10 && head->previous == NULL);
    assert(!remove_value(&head, 77));
    free_list(&head);
    assert(head == NULL);
    puts("Doubly linked-list tests passed.");
    return 0;
}
