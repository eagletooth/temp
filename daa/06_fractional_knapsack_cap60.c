#include <stdio.h>

struct Item {
    int weight, profit;
    double ratio;
};

int main(void) {
    struct Item items[] = {{20, 100, 0}, {30, 120, 0}, {40, 160, 0}, {10, 50, 0}};
    int n = 4, cap = 60;
    double total = 0.0;

    for (int i = 0; i < n; i++)
        items[i].ratio = (double)items[i].profit / items[i].weight;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (items[j].ratio < items[j + 1].ratio) {
                struct Item tmp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = tmp;
            }
        }
    }

    printf("Selected items:\n");
    for (int i = 0; i < n && cap > 0; i++) {
        double frac = 1.0;
        if (items[i].weight <= cap) {
            cap -= items[i].weight;
        } else {
            frac = (double)cap / items[i].weight;
            cap = 0;
        }
        total += items[i].profit * frac;
        printf("Weight: %d, Profit: %d, Ratio: %.2f, Fraction: %.2f\n",
               items[i].weight, items[i].profit, items[i].ratio, frac);
    }

    printf("Maximum profit: %.2f\n", total);
    return 0;
}
