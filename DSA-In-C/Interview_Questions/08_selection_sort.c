/* Interview problem: selection sort.
 * Time: O(n^2) in all cases | Extra space: O(1)
 */
#include <stdio.h>
#include <stddef.h>

static void selection_sort(int a[], size_t n) {
    for (size_t i = 0; i < n; ++i) {
        size_t minimum = i;
        for (size_t j = i + 1; j < n; ++j)
            if (a[j] < a[minimum]) minimum = j;
        if (minimum != i) {
            int temp = a[i]; a[i] = a[minimum]; a[minimum] = temp;
        }
    }
}
int main(void) {
    int a[] = {29, 10, 14, 37, 13};
    size_t n = sizeof a / sizeof a[0];
    selection_sort(a, n);
    printf("Sorted: ");
    for (size_t i = 0; i < n; ++i) printf("%s%d", i ? " " : "", a[i]);
    putchar('\n');
    return 0;
}
