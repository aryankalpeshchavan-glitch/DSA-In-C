/* Interview problem: merge two sorted arrays into a third sorted array.
 * Time: O(n + m) | Extra space: O(n + m)
 */
#include <stdio.h>
#include <stddef.h>

static void merge(const int a[], size_t n, const int b[], size_t m, int out[]) {
    size_t i = 0, j = 0, k = 0;
    while (i < n && j < m) out[k++] = (a[i] <= b[j]) ? a[i++] : b[j++];
    while (i < n) out[k++] = a[i++];
    while (j < m) out[k++] = b[j++];
}
int main(void) {
    const int a[] = {1, 4, 7, 9};
    const int b[] = {2, 3, 8, 10, 12};
    int out[(sizeof a / sizeof a[0]) + (sizeof b / sizeof b[0])];
    size_t n = sizeof a / sizeof a[0], m = sizeof b / sizeof b[0];
    merge(a, n, b, m, out);
    printf("Merged array: ");
    for (size_t i = 0; i < n + m; ++i) printf("%s%d", i ? " " : "", out[i]);
    putchar('\n');
    return 0;
}
