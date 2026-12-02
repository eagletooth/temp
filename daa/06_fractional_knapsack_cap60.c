#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    int weight;
    int profit;
    double ratio;
    double fraction;
    double profit_gained;
} Item;

static int compare_items_desc(const void *lhs, const void *rhs) {
    const Item *a = (const Item *)lhs;
    const Item *b = (const Item *)rhs;

    long long cross_a = (long long)a->profit * (long long)b->weight;
    long long cross_b = (long long)b->profit * (long long)a->weight;

    if (cross_b > cross_a) {
        return 1;
    }
    if (cross_b < cross_a) {
        return -1;
    }
    return (a->id > b->id) - (a->id < b->id);
}

static double fractional_knapsack(const Item *input_items, size_t n, int capacity, Item *selected_out) {
    for (size_t i = 0; i < n; ++i) {
        selected_out[i] = input_items[i];
        selected_out[i].ratio = (double)input_items[i].profit / (double)input_items[i].weight;
        selected_out[i].fraction = 0.0;
        selected_out[i].profit_gained = 0.0;
    }

    qsort(selected_out, n, sizeof(Item), compare_items_desc);

    int remaining = capacity;
    double total_profit = 0.0;

    for (size_t i = 0; i < n; ++i) {
        if (remaining <= 0) {
            break;
        }
        if (selected_out[i].weight <= remaining) {
            selected_out[i].fraction = 1.0;
            selected_out[i].profit_gained = (double)selected_out[i].profit;
            remaining -= selected_out[i].weight;
        } else {
            selected_out[i].fraction = (double)remaining / (double)selected_out[i].weight;
            selected_out[i].profit_gained = selected_out[i].fraction * (double)selected_out[i].profit;
            remaining = 0;
        }
        total_profit += selected_out[i].profit_gained;
    }

    return total_profit;
}

static void print_separator(void) {
    for (int i = 0; i < 70; ++i) {
        putchar('=');
    }
    putchar('\n');
}

int main(void) {
    const int capacity = 60;
    const Item items[] = {
        {1, 20, 100, 0.0, 0.0, 0.0},
        {2, 30, 120, 0.0, 0.0, 0.0},
        {3, 40, 160, 0.0, 0.0, 0.0},
        {4, 10,  50, 0.0, 0.0, 0.0}
    };
    const size_t n = sizeof(items) / sizeof(items[0]);

    Item *result = malloc(n * sizeof(Item));
    if (result == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    double max_profit = fractional_knapsack(items, n, capacity, result);

    print_separator();
    printf("Question 06: Fractional Knapsack (Greedy, Capacity = 60)\n");
    print_separator();
    printf("Input:\n");
    printf("  Capacity : %d\n", capacity);
    printf("  Items    : ");
    for (size_t i = 0; i < n; ++i) {
        printf("(w=%d, p=%d)%s", items[i].weight, items[i].profit, (i + 1 < n) ? ", " : "\n");
    }
    printf("Output:\n");
    printf("  Sorted by profit/weight ratio (descending):\n");
    for (size_t i = 0; i < n; ++i) {
        printf("    Item %d : weight = %2d, profit = %3d, ratio = %.2f, fraction = %.2f, profit gained = %6.2f\n",
               result[i].id,
               result[i].weight,
               result[i].profit,
               result[i].ratio,
               result[i].fraction,
               result[i].profit_gained);
    }
    printf("  Maximum Profit : %.2f\n", max_profit);
    printf("Complexity:\n");
    printf("  Time  : O(n log n)\n");
    printf("  Space : O(n)\n");
    print_separator();

    free(result);
    return EXIT_SUCCESS;
}
