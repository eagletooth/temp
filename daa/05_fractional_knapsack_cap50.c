#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    double weight;
    double profit;
    double ratio;
} Item;

typedef struct {
    int item_id;
    double weight_taken;
    double item_weight;
    double ratio;
    double fraction;
    double profit_gained;
} Selection;

/* Merge two sorted subarrays of items ordered by profit/weight descending. */
static void merge_items(Item *items, Item *temp, size_t left, size_t mid, size_t right) {
    size_t i = left;
    size_t j = mid + 1;
    size_t k = left;

    while (i <= mid && j <= right) {
        if (items[i].ratio >= items[j].ratio) {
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
    for (size_t idx = left; idx <= right; ++idx) {
        items[idx] = temp[idx];
    }
}

static void merge_sort_rec(Item *items, Item *temp, size_t left, size_t right) {
    if (left >= right) {
        return;
    }
    size_t mid = left + (right - left) / 2;
    merge_sort_rec(items, temp, left, mid);
    merge_sort_rec(items, temp, mid + 1, right);
    merge_items(items, temp, left, mid, right);
}

/* Sort items in descending order of profit/weight ratio in O(n log n) time, O(n) space. */
static int sort_items_by_ratio_desc(Item *items, size_t n) {
    if (n <= 1) {
        return 0;
    }
    Item *temp = malloc(n * sizeof(*temp));
    if (temp == NULL) {
        return -1;
    }
    merge_sort_rec(items, temp, 0, n - 1);
    free(temp);
    return 0;
}

/* Greedily fill knapsack up to capacity; returns number of selected entries. */
static size_t fractional_knapsack(Item *items, size_t n, double capacity,
                                  Selection *selections, double *total_profit) {
    *total_profit = 0.0;
    if (n == 0 || capacity <= 0.0) {
        return 0;
    }

    double remaining = capacity;
    size_t selected_count = 0;

    for (size_t i = 0; i < n && remaining > 0.0; ++i) {
        if (items[i].weight <= 0.0) {
            continue;
        }
        double take_weight = (items[i].weight <= remaining) ? items[i].weight : remaining;
        double fraction = take_weight / items[i].weight;
        double gained = items[i].profit * fraction;

        selections[selected_count++] = (Selection){
            .item_id = items[i].id,
            .weight_taken = take_weight,
            .item_weight = items[i].weight,
            .ratio = items[i].ratio,
            .fraction = fraction,
            .profit_gained = gained,
        };

        *total_profit += gained;
        remaining -= take_weight;
    }

    return selected_count;
}

static void print_banner(void) {
    puts("======================================================================");
    puts("Question 05: Fractional Knapsack (Greedy, Capacity = 50)");
    puts("======================================================================");
}

int main(void) {
    const double capacity = 50.0;
    Item items[] = {
        {.id = 1, .weight = 10.0, .profit = 60.0, .ratio = 0.0},
        {.id = 2, .weight = 20.0, .profit = 100.0, .ratio = 0.0},
        {.id = 3, .weight = 30.0, .profit = 120.0, .ratio = 0.0},
    };
    const size_t n = sizeof(items) / sizeof(items[0]);

    for (size_t i = 0; i < n; ++i) {
        items[i].ratio = (items[i].weight > 0.0) ? (items[i].profit / items[i].weight) : 0.0;
    }

    print_banner();
    puts("Input:");
    printf("  Capacity : %.0f\n", capacity);
    printf("  Items (weight, profit) :");
    for (size_t i = 0; i < n; ++i) {
        printf(" (%.0f, %.0f)%s", items[i].weight, items[i].profit,
               (i + 1 < n) ? "," : "\n");
    }

    if (sort_items_by_ratio_desc(items, n) != 0) {
        fprintf(stderr, "Error: memory allocation failed during sorting.\n");
        return EXIT_FAILURE;
    }

    Selection *selections = malloc(n * sizeof(*selections));
    if (selections == NULL) {
        fprintf(stderr, "Error: memory allocation failed for selections.\n");
        return EXIT_FAILURE;
    }

    double max_profit = 0.0;
    size_t selected_count = fractional_knapsack(items, n, capacity, selections, &max_profit);

    puts("Output:");
    puts("  Sorted by Profit/Weight Ratio (Descending):");
    for (size_t i = 0; i < n; ++i) {
        printf("    Item %d : weight = %5.2f, profit = %6.2f, ratio = %.2f\n",
               items[i].id, items[i].weight, items[i].profit, items[i].ratio);
    }

    puts("  Greedy Selection:");
    for (size_t i = 0; i < selected_count; ++i) {
        const Selection *s = &selections[i];
        printf("    Item %d : fraction = %.2f (%.2f / %.2f), profit gained = %.2f\n",
               s->item_id, s->fraction, s->weight_taken, s->item_weight, s->profit_gained);
    }
    printf("  Maximum Profit : %.2f\n", max_profit);

    puts("Complexity:");
    puts("  Time  : O(n log n) [sorting items by profit/weight ratio]");
    puts("  Space : O(n)       [auxiliary merge buffer and selection list]");
    puts("======================================================================");

    free(selections);
    return EXIT_SUCCESS;
}
