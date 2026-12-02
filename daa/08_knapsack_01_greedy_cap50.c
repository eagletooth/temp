#include <stdio.h>
#include <stdlib.h>

#define LINE_WIDTH 70

typedef struct {
    int id;
    int weight;
    int profit;
    double ratio;
} Item;

typedef struct {
    int total_weight;
    int total_profit;
} KnapsackResult;

static void print_separator(void)
{
    for (int i = 0; i < LINE_WIDTH; ++i) {
        putchar('=');
    }
    putchar('\n');
}

/* Compare items by profit/weight ratio descending; break ties by item id ascending. */
static int compare_items_by_ratio_desc(const void *lhs, const void *rhs)
{
    const Item *a = (const Item *)lhs;
    const Item *b = (const Item *)rhs;

    long long cross_a = (long long)a->profit * (long long)b->weight;
    long long cross_b = (long long)b->profit * (long long)a->weight;

    if (cross_a < cross_b) {
        return 1;
    }
    if (cross_a > cross_b) {
        return -1;
    }
    return (a->id > b->id) - (a->id < b->id);
}

/* Greedy 0/1 Knapsack: sort by P/W ratio descending and take whole items that fit. */
static KnapsackResult solve_knapsack_greedy(Item items[], int n, int capacity, int taken[])
{
    for (int i = 0; i < n; ++i) {
        items[i].ratio = (double)items[i].profit / (double)items[i].weight;
    }

    qsort(items, (size_t)n, sizeof(Item), compare_items_by_ratio_desc);

    KnapsackResult res = {0, 0};
    for (int i = 0; i < n; ++i) {
        if (res.total_weight + items[i].weight <= capacity) {
            taken[i] = 1;
            res.total_weight += items[i].weight;
            res.total_profit += items[i].profit;
        } else {
            taken[i] = 0;
        }
    }

    return res;
}

/* Exact 0/1 Knapsack DP (O(n * W)) used as an informational baseline. */
static int solve_knapsack_dp_exact(const Item items[], int n, int capacity)
{
    int *dp = calloc((size_t)capacity + 1U, sizeof(int));
    if (dp == NULL) {
        fprintf(stderr, "Error: memory allocation failed for DP table.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < n; ++i) {
        int w = items[i].weight;
        int p = items[i].profit;
        for (int c = capacity; c >= w; --c) {
            int candidate = dp[c - w] + p;
            if (candidate > dp[c]) {
                dp[c] = candidate;
            }
        }
    }

    int optimal = dp[capacity];
    free(dp);
    return optimal;
}

static void print_input(const Item items[], int n, int capacity)
{
    printf("Input:\n");
    printf("  Knapsack Capacity : %d\n", capacity);
    printf("  Items (id, weight, profit):\n");
    for (int i = 0; i < n; ++i) {
        printf("    Item %d : (%d, %d)\n", items[i].id, items[i].weight, items[i].profit);
    }
}

static void print_output(const Item sorted_items[], const int taken[], int n,
                         int capacity, KnapsackResult greedy, int dp_optimal)
{
    printf("Output:\n");
    printf("  Sorted by P/W Ratio (descending):\n");
    for (int i = 0; i < n; ++i) {
        printf("    Item %d : weight = %2d, profit = %3d, P/W = %4.2f -> %s\n",
               sorted_items[i].id,
               sorted_items[i].weight,
               sorted_items[i].profit,
               sorted_items[i].ratio,
               taken[i] ? "TAKEN" : "SKIPPED (exceeds remaining capacity)");
    }
    printf("  Total Weight  : %d/%d\n", greedy.total_weight, capacity);
    printf("  Greedy Profit : %d\n", greedy.total_profit);
    printf("  Note (DP Exact Optimal) : %d (items (20, 100) + (30, 120) = weight 50/50).\n",
           dp_optimal);
    printf("    Greedy by P/W ratio is suboptimal for 0/1 Knapsack because whole-item\n");
    printf("    constraints leave %d units of unused capacity that cannot be split.\n",
           capacity - greedy.total_weight);
}

static void print_complexity(void)
{
    printf("Complexity:\n");
    printf("  Time  : O(n log n)  [sorting n items by P/W ratio; greedy scan is O(n)]\n");
    printf("  Space : O(n)        [item array and selection flags; O(1) auxiliary beyond input]\n");
}

int main(void)
{
    const int capacity = 50;
    Item items[] = {
        {1, 10, 60, 0.0},
        {2, 20, 100, 0.0},
        {3, 30, 120, 0.0}
    };
    const int n = (int)(sizeof(items) / sizeof(items[0]));
    int taken[3] = {0};

    print_separator();
    printf("Question 08: 0/1 Knapsack (Greedy by P/W Ratio, Capacity = 50)\n");
    print_separator();

    print_input(items, n, capacity);

    int dp_optimal = solve_knapsack_dp_exact(items, n, capacity);
    KnapsackResult greedy = solve_knapsack_greedy(items, n, capacity, taken);

    print_output(items, taken, n, capacity, greedy, dp_optimal);
    print_complexity();
    print_separator();

    return 0;
}
