#include <stdio.h>

struct Item {
    int weight, profit;
    double ratio;
};

int main(void) {
    struct Item items[] = {
        {10, 60, 0.0},
        {20, 100, 0.0},
        {30, 120, 0.0}
    };
    int n = 3;
    int capacity = 50;

    for (int i = 0; i < n; i++) {
        items[i].ratio = (double)items[i].profit / items[i].weight;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (items[j].ratio > items[i].ratio) {
                struct Item temp = items[i];
                items[i] = items[j];
                items[j] = temp;
            }
        }
    }

    int remaining = capacity;
    int total_profit = 0;

    printf("Selected items (weight, profit):\n");
    for (int i = 0; i < n; i++) {
        if (items[i].weight <= remaining) {
            remaining -= items[i].weight;
            total_profit += items[i].profit;
            printf("  (%d, %d)\n", items[i].weight, items[i].profit);
        }
    }

    printf("Maximum profit: %d\n", total_profit);
    return 0;
}
