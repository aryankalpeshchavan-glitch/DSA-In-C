/* Interview problem: bubble sort with early exit.
 * Best: O(n) | Average/Worst: O(n^2) | Extra space: O(1)
 */
#include <stdio.h>
#include <stddef.h>

static void bubble_sort(int a[], size_t n) {
    for (size_t end = n; end > 1; --end) {
        int swapped = 0;
        for (size_t i = 1; i < end; ++i) {
            if (a[i - 1] > a[i]) {
                int temp = a[i - 1]; a[i - 1] = a[i]; a[i] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}
int main(void) {
    int a[] = {64, 34, 25, 12, 22, 11, 90};
    size_t n = sizeof a / sizeof a[0];
    bubble_sort(a, n);
    printf("Sorted: ");
    for (size_t i = 0; i < n; ++i) printf("%s%d", i ? " " : "", a[i]);
    putchar('\n');
    return 0;
}
