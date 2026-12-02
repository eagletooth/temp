#include <stdio.h>

struct Item {
    int weight, profit;
    double ratio;
};

static void sortByRatio(struct Item items[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (items[j].ratio < items[j + 1].ratio) {
                struct Item tmp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = tmp;
            }
        }
    }
}

int main(void) {
    struct Item items[] = {
        {20, 100, 0.0}, {30, 120, 0.0}, {40, 160, 0.0}, {10, 50, 0.0}
    };
    int n = 4;
    int capacity = 60, remaining = capacity, totalProfit = 0;

    for (int i = 0; i < n; i++) {
        items[i].ratio = (double)items[i].profit / items[i].weight;
    }

    sortByRatio(items, n);

    printf("Selected items (weight, profit):\n");
    for (int i = 0; i < n; i++) {
        if (items[i].weight <= remaining) {
            remaining -= items[i].weight;
            totalProfit += items[i].profit;
            printf("  weight=%d, profit=%d, ratio=%.2f\n",
                   items[i].weight, items[i].profit, items[i].ratio);
        }
    }

    printf("Maximum profit: %d\n", totalProfit);
    return 0;
}
