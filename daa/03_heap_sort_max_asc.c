#include <stddef.h>
#include <stdio.h>

static void swap_int(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* Iterative max-heapify (sift-down) to maintain O(1) auxiliary space. */
static void heapify_max(int arr[], size_t heap_size, size_t root) {
    size_t current = root;

    while (1) {
        size_t largest = current;
        size_t left = 2 * current + 1;
        size_t right = 2 * current + 2;

        if (left < heap_size && arr[left] > arr[largest]) {
            largest = left;
        }
        if (right < heap_size && arr[right] > arr[largest]) {
            largest = right;
        }

        if (largest == current) {
            break;
        }

        swap_int(&arr[current], &arr[largest]);
        current = largest;
    }
}

static void build_max_heap(int arr[], size_t n) {
    if (n < 2) {
        return;
    }

    for (size_t i = n / 2; i > 0; --i) {
        heapify_max(arr, n, i - 1);
    }
}

static void extract_max_to_ascending(int arr[], size_t n) {
    if (n < 2) {
        return;
    }

    for (size_t end = n - 1; end > 0; --end) {
        swap_int(&arr[0], &arr[end]);
        heapify_max(arr, end, 0);
    }
}

static void print_array(const char *prefix, const int arr[], size_t n) {
    printf("%s[", prefix);
    for (size_t i = 0; i < n; ++i) {
        printf("%d%s", arr[i], (i + 1 < n) ? ", " : "");
    }
    printf("]\n");
}

int main(void) {
    int data[] = {25, 69, 38, 46, 82, 96, 25, 67, 105, 236};
    const size_t n = sizeof(data) / sizeof(data[0]);

    printf("======================================================================\n");
    printf("Question 03: Heap Sort (Max Heap -> Ascending Order)\n");
    printf("======================================================================\n");

    printf("Input:\n");
    printf("  Array (n = %zu) : ", n);
    print_array("", data, n);

    build_max_heap(data, n);

    printf("Output:\n");
    print_array("  Constructed Max Heap : ", data, n);

    extract_max_to_ascending(data, n);
    print_array("  Sorted (Ascending)   : ", data, n);

    printf("Complexity:\n");
    printf("  Time  : O(n log n) (Build Max Heap: O(n), Extraction Phase: O(n log n))\n");
    printf("  Space : O(1) auxiliary (in-place iterative heapify)\n");
    printf("======================================================================\n");

    return 0;
}
