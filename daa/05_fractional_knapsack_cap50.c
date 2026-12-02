#include <stdio.h>

struct Item { int weight, profit; double ratio; };

static void sort_by_ratio(struct Item items[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (items[j].ratio < items[j + 1].ratio) {
                struct Item tmp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = tmp;
            }
        }
    }
}

int main(void) {
    int capacity = 50;
    struct Item items[] = {{10, 60, 0.0}, {20, 100, 0.0}, {30, 120, 0.0}};
    int n = sizeof(items) / sizeof(items[0]);

    for (int i = 0; i < n; i++) {
        items[i].ratio = (double)items[i].profit / items[i].weight;
    }

    sort_by_ratio(items, n);

    double total_profit = 0.0;
    int remaining = capacity;

    for (int i = 0; i < n && remaining > 0; i++) {
        double fraction = (items[i].weight <= remaining)
                              ? 1.0
                              : (double)remaining / items[i].weight;
        total_profit += items[i].profit * fraction;
        remaining -= (items[i].weight <= remaining) ? items[i].weight : remaining;
        printf("Weight: %d, Profit: %d, Ratio: %.2f, Fraction: %.2f\n",
               items[i].weight, items[i].profit, items[i].ratio, fraction);
    }

    printf("Maximum profit: %.2f\n", total_profit);
    return 0;
}
