#include <stdio.h>

static void shellSort(int arr[], int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

int main(void) {
    int arr[] = {69, 38, 46, 25, 67, 64, 85};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));

    shellSort(arr, n);

    printf("Sorted array:");
    for (int i = 0; i < n; i++) {
        printf(" %d", arr[i]);
    }
    printf("\nTime Complexity: O(n^2) worst, O(n log n) best | Space Complexity: O(1)\n");
    return 0;
}
