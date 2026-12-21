/* Interview problem: move all zeroes to the end, preserving non-zero order.
 * Time: O(n) | Extra space: O(1)
 */
#include <stdio.h>
#include <stddef.h>

static void move_zeros(int a[], size_t n) {
    size_t write = 0;
    for (size_t read = 0; read < n; ++read) {
        if (a[read] != 0) a[write++] = a[read];
    }
    while (write < n) a[write++] = 0;
}
int main(void) {
    int a[] = {0, 1, 0, 3, 12, 0, 5};
    size_t n = sizeof a / sizeof a[0];
    printf("Before: 0 1 0 3 12 0 5\nAfter:  ");
    move_zeros(a, n);
    for (size_t i = 0; i < n; ++i) printf("%s%d", i ? " " : "", a[i]);
    putchar('\n');
    return 0;
}
