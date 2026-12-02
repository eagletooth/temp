#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    int weight;
    int profit;
    double ratio;
    bool selected;
} Item;

/*
 * Compares two items for descending profit/weight ratio order.
 * Uses integer cross-multiplication to avoid floating-point rounding issues,
 * breaking ties by original item ID ascending.
 */
static int compare_items_desc(const Item *a, const Item *b) {
    long long lhs = (long long)a->profit * (long long)b->weight;
    long long rhs = (long long)b->profit * (long long)a->weight;
    if (lhs > rhs) {
        return -1;
    }
    if (lhs < rhs) {
        return 1;
    }
    return (a->id < b->id) ? -1 : (a->id > b->id ? 1 : 0);
}

static void merge_items(Item *items, Item *temp, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (compare_items_desc(&items[i], &items[j]) <= 0) {
            temp[k++] = items[i++];
        } else {
            temp[k++] = items[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = items[i++];
    }
    while (j <= right) {
        temp[k++] = items[j++];
    }

    for (int idx = left; idx <= right; ++idx) {
        items[idx] = temp[idx];
    }
}

static void merge_sort_items(Item *items, Item *temp, int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    merge_sort_items(items, temp, left, mid);
    merge_sort_items(items, temp, mid + 1, right);
    merge_items(items, temp, left, mid, right);
}

static int sort_items_by_ratio(Item *items, int n) {
    if (n <= 1) {
        return 0;
    }
    Item *temp = malloc((size_t)n * sizeof(*temp));
    if (temp == NULL) {
        return -1;
    }
    merge_sort_items(items, temp, 0, n - 1);
    free(temp);
    return 0;
}

static int solve_knapsack_01_greedy(Item *items, int n, int capacity,
                                    int *total_weight, int *total_profit) {
    if (sort_items_by_ratio(items, n) != 0) {
        return -1;
    }

    int remaining = capacity;
    int weight_sum = 0;
    int profit_sum = 0;

    for (int i = 0; i < n; ++i) {
        if (items[i].weight <= remaining) {
            items[i].selected = true;
            remaining -= items[i].weight;
            weight_sum += items[i].weight;
            profit_sum += items[i].profit;
        } else {
            items[i].selected = false;
        }
    }

    *total_weight = weight_sum;
    *total_profit = profit_sum;
    return 0;
}

static void print_banner(void) {
    printf("======================================================================\n");
    printf("Question 07: 0/1 Knapsack (Greedy by P/W Ratio, Capacity = 60)\n");
    printf("======================================================================\n");
}

static void print_input(const Item *items, int n, int capacity) {
    printf("Input:\n");
    printf("  Capacity : %d\n", capacity);
    printf("  Items (weight, profit):\n");
    for (int i = 0; i < n; ++i) {
        printf("    Item %d : (%d, %d)  [P/W = %.2f]\n",
               items[i].id, items[i].weight, items[i].profit, items[i].ratio);
    }
}

static void print_output(const Item *items, int n, int capacity,
                         int total_weight, int total_profit) {
    printf("Output:\n");
    printf("  Greedy Selection Order (sorted by P/W ratio descending):\n");
    printf("  %-6s  %-8s  %-8s  %-8s  %-8s\n",
           "Item", "Weight", "Profit", "P/W", "Status");
    printf("  %-6s  %-8s  %-8s  %-8s  %-8s\n",
           "------", "--------", "--------", "--------", "--------");

    for (int i = 0; i < n; ++i) {
        printf("  %-6d  %-8d  %-8d  %-8.2f  %s\n",
               items[i].id,
               items[i].weight,
               items[i].profit,
               items[i].ratio,
               items[i].selected ? "SELECTED" : "SKIPPED");
    }

    printf("\n");
    printf("  Total Weight   : %d/%d\n", total_weight, capacity);
    printf("  Maximum Profit : %d\n", total_profit);
}

static void print_complexity(void) {
    printf("Complexity:\n");
    printf("  Time  : O(n log n)  (sorting n items by P/W ratio + O(n) greedy scan)\n");
    printf("  Space : O(n)        (item array and auxiliary merge sort buffer)\n");
    printf("======================================================================\n");
}

int main(void) {
    const int capacity = 60;
    const int weights[] = {20, 30, 40, 10};
    const int profits[] = {100, 120, 160, 50};
    const int n = (int)(sizeof(weights) / sizeof(weights[0]));

    Item *items = malloc((size_t)n * sizeof(*items));
    if (items == NULL) {
        fprintf(stderr, "Error: memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; ++i) {
        items[i].id = i + 1;
        items[i].weight = weights[i];
        items[i].profit = profits[i];
        items[i].ratio = (double)profits[i] / (double)weights[i];
        items[i].selected = false;
    }

    print_banner();
    print_input(items, n, capacity);

    int total_weight = 0;
    int total_profit = 0;
    if (solve_knapsack_01_greedy(items, n, capacity, &total_weight, &total_profit) != 0) {
        fprintf(stderr, "Error: failed to solve knapsack.\n");
        free(items);
        return EXIT_FAILURE;
    }

    print_output(items, n, capacity, total_weight, total_profit);
    print_complexity();

    free(items);
    return EXIT_SUCCESS;
}
