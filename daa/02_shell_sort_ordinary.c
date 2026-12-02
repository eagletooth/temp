#include <stddef.h>
#include <stdio.h>

static void print_array(const int *arr, size_t n) {
    putchar('[');
    for (size_t i = 0; i < n; ++i) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", arr[i]);
    }
    putchar(']');
}

static void print_ordinary_gaps(size_t n) {
    putchar('[');
    int first = 1;
    for (size_t gap = n / 2; gap > 0; gap /= 2) {
        if (!first) {
            printf(", ");
        }
        printf("%zu", gap);
        first = 0;
    }
    putchar(']');
}

static void shell_sort_ordinary(int *arr, size_t n) {
    if (arr == NULL || n < 2) {
        return;
    }

    for (size_t gap = n / 2; gap > 0; gap /= 2) {
        for (size_t i = gap; i < n; ++i) {
            int key = arr[i];
            size_t j = i;
            while (j >= gap && arr[j - gap] > key) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = key;
        }

        printf("  After gap = %-4zu : ", gap);
        print_array(arr, n);
        putchar('\n');
    }
}

static void print_separator(void) {
    for (int i = 0; i < 70; ++i) {
        putchar('=');
    }
    putchar('\n');
}

int main(void) {
    int arr[] = {69, 38, 46, 25, 67, 64, 85};
    const size_t n = sizeof(arr) / sizeof(arr[0]);

    print_separator();
    printf("Question 02: Shell Sort (Ordinary Gap Sequence)\n");
    print_separator();

    printf("Input:\n");
    printf("  Elements (n = %zu) : ", n);
    print_array(arr, n);
    putchar('\n');
    printf("  Gap Sequence     : Ordinary (n/2, n/4, ..., 1) -> ");
    print_ordinary_gaps(n);
    putchar('\n');

    printf("Output:\n");
    shell_sort_ordinary(arr, n);
    printf("  Sorted Ascending : ");
    print_array(arr, n);
    putchar('\n');

    printf("Complexity:\n");
    printf("  Time  : Best O(n log n), Average O(n log^2 n) to O(n^2), Worst O(n^2)\n");
    printf("  Space : O(1) auxiliary\n");
    print_separator();

    return 0;
}
