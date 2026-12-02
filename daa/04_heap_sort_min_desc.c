#include <stddef.h>
#include <stdio.h>

static void swap_int(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/*
 * Iterative sift-down to maintain the Min-Heap property at index `idx`
 * within a heap of size `heap_size`. Iterative form guarantees O(1)
 * auxiliary space (no recursion stack).
 */
static void min_heapify(int arr[], size_t heap_size, size_t idx) {
    while (1) {
        size_t smallest = idx;
        size_t left = 2 * idx + 1;
        size_t right = 2 * idx + 2;

        if (left < heap_size && arr[left] < arr[smallest]) {
            smallest = left;
        }
        if (right < heap_size && arr[right] < arr[smallest]) {
            smallest = right;
        }
        if (smallest == idx) {
            break;
        }
        swap_int(&arr[idx], &arr[smallest]);
        idx = smallest;
    }
}

/* Floyd's bottom-up Min-Heap construction in O(n) time. */
static void build_min_heap(int arr[], size_t n) {
    if (n < 2) {
        return;
    }
    for (size_t i = n / 2; i > 0; --i) {
        min_heapify(arr, n, i - 1);
    }
}

/*
 * Repeatedly extracts the minimum element from arr[0] and places it at
 * the end of the active heap [0..end], yielding a descending array.
 */
static void extract_min_sort_desc(int arr[], size_t n) {
    if (n < 2) {
        return;
    }
    for (size_t end = n - 1; end > 0; --end) {
        swap_int(&arr[0], &arr[end]);
        min_heapify(arr, end, 0);
    }
}

static void print_array(const int arr[], size_t n) {
    putchar('[');
    for (size_t i = 0; i < n; ++i) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", arr[i]);
    }
    putchar(']');
}

int main(void) {
    int arr[] = {46, 26, 82, 96, 25, 67, 29, 37};
    const size_t n = sizeof(arr) / sizeof(arr[0]);

    printf("======================================================================\n");
    printf("Question 04: Heap Sort (Min Heap -> Descending Order)\n");
    printf("======================================================================\n");

    printf("Input:\n");
    printf("  Array (n = %zu) : ", n);
    print_array(arr, n);
    putchar('\n');

    build_min_heap(arr, n);

    printf("Output:\n");
    printf("  Min Heap      : ");
    print_array(arr, n);
    putchar('\n');

    extract_min_sort_desc(arr, n);

    printf("  Sorted (Desc) : ");
    print_array(arr, n);
    putchar('\n');

    printf("Complexity:\n");
    printf("  Time  : O(n log n)  (Build Min Heap: O(n), Extract-Min loop: O(n log n))\n");
    printf("  Space : O(1) auxiliary\n");
    printf("======================================================================\n");

    return 0;
}
