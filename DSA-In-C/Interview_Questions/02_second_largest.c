/* Interview problem: find the second-largest DISTINCT array value.
 * Time: O(n) | Extra space: O(1)
 */
#include <stdio.h>
#include <stddef.h>
#include <limits.h>

static int second_largest(const int a[], size_t n, int *answer) {
    int largest = INT_MIN, second = INT_MIN;
    int have_largest = 0, have_second = 0;
    for (size_t i = 0; i < n; ++i) {
        if (!have_largest || a[i] > largest) {
            if (have_largest) { second = largest; have_second = 1; }
            largest = a[i]; have_largest = 1;
        } else if (a[i] < largest && (!have_second || a[i] > second)) {
            second = a[i]; have_second = 1;
        }
    }
    if (!have_second) return 0;
    *answer = second;
    return 1;
}
int main(void) {
    const int a[] = {12, 35, 1, 10, 34, 1, 35};
    int result;
    size_t n = sizeof a / sizeof a[0];
    printf("Array: 12 35 1 10 34 1 35\n");
    if (second_largest(a, n, &result)) printf("Second-largest distinct value: %d\n", result);
    else puts("No second-largest distinct value exists.");
    return 0;
}
