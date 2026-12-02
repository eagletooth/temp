#include <stdio.h>

void shellSort(int arr[], int n) {
    int gap = 1;
    while (3 * gap + 1 < n)
        gap = 3 * gap + 1;

    for (; gap > 0; gap /= 3) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > temp) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = temp;
        }
    }
}

int main(void) {
    int arr[] = {36, 69, 38, 46, 82, 96, 85};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));

    shellSort(arr, n);

    printf("Sorted array:");
    for (int i = 0; i < n; i++)
        printf(" %d", arr[i]);
    printf("\n");
    printf("Time Complexity: O(n^(3/2)) worst, O(n log n) best | Space Complexity: O(1)\n");

    return 0;
}
