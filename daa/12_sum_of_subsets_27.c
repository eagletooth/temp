#include <stdio.h>

void sumOfSubsets(int set[], int n, int target, int idx, int sum, int subset[], int len) {
    if (sum == target) {
        printf("{ ");
        for (int i = 0; i < len; i++) {
            printf("%d ", subset[i]);
        }
        printf("}\n");
        return;
    }
    if (idx == n || sum > target) {
        return;
    }

    subset[len] = set[idx];
    sumOfSubsets(set, n, target, idx + 1, sum + set[idx], subset, len + 1);
    sumOfSubsets(set, n, target, idx + 1, sum, subset, len);
}

int main(void) {
    int set[] = {4, 7, 9, 11, 13, 16};
    int n = 6, target = 27;
    int subset[6];

    printf("Subsets with sum %d:\n", target);
    sumOfSubsets(set, n, target, 0, 0, subset, 0);
    return 0;
}
