#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* Merge two sorted subarrays arr[left..mid] and arr[mid+1..right] stably. */
static void merge(int arr[], int temp[], size_t left, size_t mid, size_t right) {
    for (size_t idx = left; idx <= right; ++idx) {
        temp[idx] = arr[idx];
    }

    size_t i = left;
    size_t j = mid + 1;
    size_t k = left;

    while (i <= mid && j <= right) {
        if (temp[i] <= temp[j]) {
            arr[k++] = temp[i++];
        } else {
            arr[k++] = temp[j++];
        }
    }

    while (i <= mid) {
        arr[k++] = temp[i++];
    }

    while (j <= right) {
        arr[k++] = temp[j++];
    }
}

static void merge_sort_rec(int arr[], int temp[], size_t left, size_t right) {
    if (left >= right) {
        return;
    }

    size_t mid = left + (right - left) / 2;
    merge_sort_rec(arr, temp, left, mid);
    merge_sort_rec(arr, temp, mid + 1, right);
    merge(arr, temp, left, mid, right);
}

static int merge_sort(int arr[], size_t n) {
    if (n < 2) {
        return 0;
    }

    int *temp = malloc(n * sizeof(*temp));
    if (temp == NULL) {
        return -1;
    }

    merge_sort_rec(arr, temp, 0, n - 1);
    free(temp);
    return 0;
}

static void print_array(const char *label, const int arr[], size_t n) {
    printf("%s[", label);
    for (size_t i = 0; i < n; ++i) {
        printf("%d%s", arr[i], (i + 1 < n) ? ", " : "");
    }
    printf("]\n");
}

int main(void) {
    /* Transaction records from brief (46.82 PDF typo corrected to 46, 82). */
    int transactions[] = {25, 69, 38, 46, 82, 96, 25, 67};
    const size_t n = sizeof(transactions) / sizeof(transactions[0]);

    printf("======================================================================\n");
    printf("Question 14: Merge Sort (Divide-and-Conquer)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Transaction Records (n = %zu) : ", n);
    print_array("", transactions, n);

    if (merge_sort(transactions, n) != 0) {
        fprintf(stderr, "Error: failed to allocate merge buffer.\n");
        return EXIT_FAILURE;
    }

    printf("Output:\n");
    print_array("  Sorted Ascending            : ", transactions, n);
    printf("Complexity:\n");
    printf("  Time  : O(n log n) (Best, Average, and Worst Cases; T(n) = 2T(n/2) + O(n))\n");
    printf("  Space : O(n) auxiliary (temporary merge buffer + O(log n) recursion stack)\n");
    printf("======================================================================\n");

    return EXIT_SUCCESS;
}
