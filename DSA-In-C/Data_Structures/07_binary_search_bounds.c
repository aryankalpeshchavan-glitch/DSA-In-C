/*
 * Lower bound and upper bound for a sorted integer array.
 *
 * lower_bound returns the first index whose value is >= target, or n.
 * upper_bound returns the first index whose value is > target, or n.
 * Therefore, [lower_bound, upper_bound) is the complete target range.
 *
 * Both searches run in O(log n) time and O(1) auxiliary space.
 * The input must be sorted in non-decreasing order.
 */
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t lower_bound(const int values[], size_t n, int target) {
    size_t left = 0;
    size_t right = n; /* Half-open search interval: [left, right). */

    while (left < right) {
        size_t middle = left + (right - left) / 2;
        if (values[middle] < target) {
            left = middle + 1;
        } else {
            right = middle;
        }
    }
    return left;
}

static size_t upper_bound(const int values[], size_t n, int target) {
    size_t left = 0;
    size_t right = n;

    while (left < right) {
        size_t middle = left + (right - left) / 2;
        if (values[middle] <= target) {
            left = middle + 1;
        } else {
            right = middle;
        }
    }
    return left;
}

static void run_tests(void) {
    const int values[] = {-4, 1, 1, 1, 7, 9, 12};
    const size_t n = sizeof values / sizeof values[0];

    assert(lower_bound(values, n, 1) == 1);  /* First duplicate. */
    assert(upper_bound(values, n, 1) == 4);  /* One past last duplicate. */
    assert(lower_bound(values, n, 0) == 1);  /* Missing value between items. */
    assert(upper_bound(values, n, 0) == 1);
    assert(lower_bound(values, n, -9) == 0); /* Before first item. */
    assert(upper_bound(values, n, 99) == n); /* After last item. */
    assert(lower_bound(values, n, 12) == 6);
    assert(upper_bound(values, n, 12) == n);
    assert(lower_bound(NULL, 0, 5) == 0);    /* Empty array is safe. */
    assert(upper_bound(NULL, 0, 5) == 0);
}

int main(void) {
    const int values[] = {2, 3, 3, 3, 5, 8};
    const size_t n = sizeof values / sizeof values[0];
    const int target = 3;
    size_t first;
    size_t past_last;

    run_tests();
    first = lower_bound(values, n, target);
    past_last = upper_bound(values, n, target);

    if (first == past_last) {
        printf("%d is not present. Insertion position: %zu\\n", target, first);
    } else {
        printf("%d occurs at indexes %zu through %zu (%zu occurrences).\\n",
               target, first, past_last - 1, past_last - first);
    }
    puts("Binary-search boundary tests passed.");
    return 0;
}
