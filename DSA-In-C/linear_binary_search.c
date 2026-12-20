/*
 * Linear Search vs Binary Search
 * --------------------------------
 * A beginner-friendly example that searches for the first occurrence of a
 * target value and counts the comparisons made by each algorithm.
 *
 * Compile: gcc -std=c11 -Wall -Wextra -Wpedantic -O2 linear_binary_search.c -o search
 * Run:     ./search
 */
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define INPUT_SIZE 128

typedef struct {
    int index;                 /* -1 when the target is not present */
    size_t comparisons;
} SearchResult;

/* Read one integer safely. Returns 1 on success and 0 on EOF/input failure. */
static int read_integer(const char *prompt, int minimum, int maximum, int *value)
{
    char line[INPUT_SIZE];
    char *end = NULL;
    long parsed;

    for (;;) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }

        errno = 0;
        parsed = strtol(line, &end, 10);
        if (end == line || errno == ERANGE || parsed < minimum || parsed > maximum) {
            printf("Please enter a whole number between %d and %d.\n", minimum, maximum);
            continue;
        }

        /* Permit only whitespace after the number. */
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') {
            end++;
        }
        if (*end != '\0') {
            printf("Invalid input. Enter one whole number only.\n");
            continue;
        }

        *value = (int)parsed;
        return 1;
    }
}

/* Linear search works on sorted and unsorted arrays. */
static SearchResult linear_search(const int values[], size_t length, int target)
{
    SearchResult result = {-1, 0};

    for (size_t i = 0; i < length; i++) {
        result.comparisons++;
        if (values[i] == target) {
            result.index = (int)i;
            break;
        }
    }

    return result;
}

/* Binary search requires ascending order and returns the first matching index. */
static SearchResult binary_search_first(const int values[], size_t length, int target)
{
    size_t left = 0;
    size_t right = length; /* Half-open range: [left, right). */
    SearchResult result = {-1, 0};

    while (left < right) {
        size_t middle = left + (right - left) / 2;
        result.comparisons++;

        if (values[middle] < target) {
            left = middle + 1;
        } else {
            right = middle;
        }
    }

    if (left < length) {
        result.comparisons++;
        if (values[left] == target) {
            result.index = (int)left;
        }
    }

    return result;
}

static int is_sorted_ascending(const int values[], size_t length)
{
    for (size_t i = 1; i < length; i++) {
        if (values[i - 1] > values[i]) {
            return 0;
        }
    }
    return 1;
}

static void print_result(const char *algorithm, SearchResult result)
{
    printf("%s: ", algorithm);
    if (result.index == -1) {
        printf("target not found");
    } else {
        printf("target found at index %d (position %d)", result.index, result.index + 1);
    }
    printf("; comparisons = %zu\n", result.comparisons);
}

int main(void)
{
    int values[MAX_SIZE];
    int length_input;
    int target;
    int choice;
    size_t length;

    printf("=== Linear Search vs Binary Search ===\n");
    if (!read_integer("How many elements (1-100)? ", 1, MAX_SIZE, &length_input)) {
        return 0;
    }
    length = (size_t)length_input;

    printf("Enter %zu integer values:\n", length);
    for (size_t i = 0; i < length; i++) {
        char prompt[48];
        (void)snprintf(prompt, sizeof(prompt), "Element %zu: ", i + 1);
        if (!read_integer(prompt, INT_MIN, INT_MAX, &values[i])) {
            return 0;
        }
    }

    if (!read_integer("Value to search for: ", INT_MIN, INT_MAX, &target)) {
        return 0;
    }

    for (;;) {
        printf("\n--- Search Menu ---\n");
        printf("1. Linear search (works on any array)\n");
        printf("2. Binary search (requires ascending order)\n");
        printf("3. Compare both algorithms\n");
        printf("4. Exit\n");
        if (!read_integer("Choose an option: ", 1, 4, &choice)) {
            break;
        }

        if (choice == 1) {
            print_result("Linear search", linear_search(values, length, target));
        } else if (choice == 2 || choice == 3) {
            if (!is_sorted_ascending(values, length)) {
                printf("Binary search cannot be used: the array is not sorted in ascending order.\n");
                printf("Sort the values first, then run binary search.\n");
                continue;
            }

            SearchResult binary = binary_search_first(values, length, target);
            if (choice == 2) {
                print_result("Binary search", binary);
            } else {
                SearchResult linear = linear_search(values, length, target);
                print_result("Linear search", linear);
                print_result("Binary search", binary);
                printf("Both algorithms return the first matching index.\n");
            }
        } else {
            printf("Exiting search lesson. Keep practising!\n");
            break;
        }
    }

    return 0;
}
