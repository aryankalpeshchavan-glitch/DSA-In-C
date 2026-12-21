/* Interview problem: rotate an array right by k positions.
 * Uses three reversals. Time: O(n) | Extra space: O(1)
 */
#include <stdio.h>
#include <stddef.h>

static void reverse_range(int a[], size_t left, size_t right) {
    while (left < right) {
        --right;
        if (left >= right) break;
        int temp = a[left]; a[left] = a[right]; a[right] = temp;
        ++left;
    }
}
static void rotate_right(int a[], size_t n, size_t k) {
    if (n == 0) return;
    k %= n;
    if (k == 0) return;
    reverse_range(a, 0, n);
    reverse_range(a, 0, k);
    reverse_range(a, k, n);
}
int main(void) {
    int a[] = {1, 2, 3, 4, 5, 6, 7};
    size_t n = sizeof a / sizeof a[0], k = 3;
    printf("Before: 1 2 3 4 5 6 7\n");
    rotate_right(a, n, k);
    printf("After rotating right by %zu: ", k);
    for (size_t i = 0; i < n; ++i) printf("%s%d", i ? " " : "", a[i]);
    putchar('\n');
    return 0;
}
