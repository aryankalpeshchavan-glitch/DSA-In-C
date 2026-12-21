/* Interview problem: reverse an array in place.
 * Time: O(n) | Extra space: O(1)
 * Compile: gcc -std=c11 -Wall -Wextra -Wpedantic 01_reverse_array.c -o reverse
 */
#include <stdio.h>
#include <stddef.h>

static void reverse(int a[], size_t n) {
    size_t left = 0, right = n;
    while (left < right) {
        --right;
        if (left >= right) break;
        int temp = a[left];
        a[left] = a[right];
        a[right] = temp;
        ++left;
    }
}
static void print_array(const int a[], size_t n) {
    for (size_t i = 0; i < n; ++i) printf("%s%d", i ? " " : "", a[i]);
    putchar('\n');
}
int main(void) {
    int a[] = {10, 20, 30, 40, 50};
    size_t n = sizeof a / sizeof a[0];
    printf("Before: "); print_array(a, n);
    reverse(a, n);
    printf("After:  "); print_array(a, n);
    return 0;
}
