/* Interview problem: maximum sum of a contiguous subarray (Kadane's algorithm).
 * Time: O(n) | Extra space: O(1)
 */
#include <stdio.h>
#include <stddef.h>

static long long max_subarray_sum(const int a[], size_t n) {
    if (n == 0) return 0;
    long long current = a[0], best = a[0];
    for (size_t i = 1; i < n; ++i) {
        long long extend = current + a[i];
        current = (a[i] > extend) ? a[i] : extend;
        if (current > best) best = current;
    }
    return best;
}
int main(void) {
    const int a[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    size_t n = sizeof a / sizeof a[0];
    printf("Maximum contiguous subarray sum: %lld\n", max_subarray_sum(a, n));
    return 0;
}
