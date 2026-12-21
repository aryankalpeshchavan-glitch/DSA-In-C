/* Interview problem: insertion sort.
 * Best: O(n) | Average/Worst: O(n^2) | Extra space: O(1)
 */
#include <stdio.h>
#include <stddef.h>

static void insertion_sort(int a[], size_t n) {
    for (size_t i = 1; i < n; ++i) {
        int key = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1] > key) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = key;
    }
}
int main(void) {
    int a[] = {12, 11, 13, 5, 6};
    size_t n = sizeof a / sizeof a[0];
    insertion_sort(a, n);
    printf("Sorted: ");
    for (size_t i = 0; i < n; ++i) printf("%s%d", i ? " " : "", a[i]);
    putchar('\n');
    return 0;
}
