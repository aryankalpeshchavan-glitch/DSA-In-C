/* Interview problem: sort an integer array using merge sort.
 * Time: O(n log n) in best/average/worst cases.
 * Extra space: O(n) for the temporary merge buffer.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

static void merge(int a[], int temp[], size_t left, size_t mid, size_t right) {
    size_t i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (a[i] <= a[j]) temp[k++] = a[i++];
        else temp[k++] = a[j++];
    }
    while (i < mid) temp[k++] = a[i++];
    while (j < right) temp[k++] = a[j++];
    for (k = left; k < right; ++k) a[k] = temp[k];
}

static void merge_sort_range(int a[], int temp[], size_t left, size_t right) {
    if (right - left < 2) return;
    size_t mid = left + (right - left) / 2;
    merge_sort_range(a, temp, left, mid);
    merge_sort_range(a, temp, mid, right);
    merge(a, temp, left, mid, right);
}

/* Returns 1 on success, 0 for invalid input or allocation failure. */
static int merge_sort(int a[], size_t n) {
    if (n < 2) return 1;
    if (a == NULL || n > (size_t)-1 / sizeof *a) return 0;
    int *temp = malloc(n * sizeof *temp);
    if (temp == NULL) return 0;
    merge_sort_range(a, temp, 0, n);
    free(temp);
    return 1;
}

int main(void) {
    int values[] = {38, 27, 43, 3, 9, 82, 10};
    const size_t n = sizeof values / sizeof values[0];
    if (!merge_sort(values, n)) {
        fputs("Unable to sort: invalid input or insufficient memory.\n", stderr);
        return EXIT_FAILURE;
    }
    printf("Sorted array: ");
    for (size_t i = 0; i < n; ++i) printf("%d%s", values[i], i + 1 == n ? "\n" : " ");
    return EXIT_SUCCESS;
}
