/* Interview problem: remove duplicates from a sorted array in place.
 * Returns the new logical length; the first returned elements are unique.
 * Time: O(n) | Extra space: O(1)
 */
#include <stdio.h>
#include <stddef.h>

static size_t remove_duplicates(int a[], size_t n) {
    if (n == 0) return 0;
    size_t write = 1;
    for (size_t read = 1; read < n; ++read) {
        if (a[read] != a[write - 1]) a[write++] = a[read];
    }
    return write;
}
int main(void) {
    int a[] = {1, 1, 2, 2, 2, 3, 4, 4, 5};
    size_t n = sizeof a / sizeof a[0];
    size_t unique = remove_duplicates(a, n);
    printf("Unique elements (%zu): ", unique);
    for (size_t i = 0; i < unique; ++i) printf("%s%d", i ? " " : "", a[i]);
    putchar('\n');
    return 0;
}
