#include <stddef.h>
#include <stdio.h>

static void print_array(const int *arr, size_t n) {
    printf("[");
    for (size_t i = 0; i < n; ++i) {
        printf("%d", arr[i]);
        if (i + 1 < n) {
            printf(", ");
        }
    }
    printf("]");
}

static size_t compute_initial_knuth_gap(size_t n) {
    if (n < 2) {
        return 0;
    }
    size_t h = 1;
    while (h < n / 3) {
        h = 3 * h + 1;
    }
    return h;
}

static void print_knuth_gaps(size_t initial_gap) {
    printf("[");
    for (size_t h = initial_gap; h > 0; h = (h - 1) / 3) {
        printf("%zu", h);
        if ((h - 1) / 3 > 0) {
            printf(", ");
        }
    }
    printf("]");
}

static void gapped_insertion_sort(int *arr, size_t n, size_t gap) {
    for (size_t i = gap; i < n; ++i) {
        int key = arr[i];
        size_t j = i;
        while (j >= gap && arr[j - gap] > key) {
            arr[j] = arr[j - gap];
            j -= gap;
        }
        arr[j] = key;
    }
}

static void shell_sort_knuth(int *arr, size_t n) {
    size_t gap = compute_initial_knuth_gap(n);
    while (gap > 0) {
        gapped_insertion_sort(arr, n, gap);
        printf("  After gap %zu  : ", gap);
        print_array(arr, n);
        printf("\n");
        gap = (gap - 1) / 3;
    }
}

int main(void) {
    int arr[] = {36, 69, 38, 46, 82, 96, 85};
    const size_t n = sizeof(arr) / sizeof(arr[0]);
    const size_t initial_gap = compute_initial_knuth_gap(n);

    printf("======================================================================\n");
    printf("Question 01: Shell Sort (Knuth's Gap Sequence)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Array (n = %zu)  : ", n);
    print_array(arr, n);
    printf("\n");
    printf("  Knuth Gaps     : ");
    print_knuth_gaps(initial_gap);
    printf("\n");
    printf("Output:\n");
    shell_sort_knuth(arr, n);
    printf("  Sorted Array : ");
    print_array(arr, n);
    printf("\n");
    printf("Complexity:\n");
    printf("  Time  : Best O(n log n), Average O(n^1.25), Worst O(n^(3/2))\n");
    printf("  Space : O(1) auxiliary\n");
    printf("======================================================================\n");

    return 0;
}
