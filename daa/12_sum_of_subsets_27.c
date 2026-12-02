#include <stddef.h>
#include <stdio.h>

typedef struct {
    const int *set;
    const int *suffix_sum;
    size_t n;
    int target;
    int *chosen;
    size_t count;
} SubsetContext;

static void print_set(const int *arr, size_t n) {
    printf("{");
    for (size_t i = 0; i < n; ++i) {
        printf("%d", arr[i]);
        if (i + 1 < n) {
            printf(", ");
        }
    }
    printf("}");
}

static void build_suffix_sums(const int *arr, size_t n, int *suffix_sum) {
    suffix_sum[n] = 0;
    for (size_t i = n; i > 0; --i) {
        suffix_sum[i - 1] = suffix_sum[i] + arr[i - 1];
    }
}

static void print_solution(size_t index, const int *subset, size_t len, int sum) {
    printf("  Subset %zu : ", index);
    print_set(subset, len);
    printf(" (sum = %d)\n", sum);
}

static void sum_of_subsets(SubsetContext *ctx, size_t idx, int current_sum, size_t subset_len) {
    if (current_sum == ctx->target) {
        ctx->count++;
        print_solution(ctx->count, ctx->chosen, subset_len, current_sum);
        return;
    }

    if (idx == ctx->n || current_sum > ctx->target ||
        current_sum + ctx->suffix_sum[idx] < ctx->target) {
        return;
    }

    /* Include branch */
    if (current_sum + ctx->set[idx] <= ctx->target) {
        ctx->chosen[subset_len] = ctx->set[idx];
        sum_of_subsets(ctx, idx + 1, current_sum + ctx->set[idx], subset_len + 1);
    }

    /* Exclude branch with suffix-sum pruning */
    if (current_sum + ctx->suffix_sum[idx + 1] >= ctx->target) {
        sum_of_subsets(ctx, idx + 1, current_sum, subset_len);
    }
}

int main(void) {
    const int set[] = {4, 7, 9, 11, 13, 16};
    const size_t n = sizeof(set) / sizeof(set[0]);
    const int target = 27;

    int suffix_sum[sizeof(set) / sizeof(set[0]) + 1];
    int chosen[sizeof(set) / sizeof(set[0])];

    build_suffix_sums(set, n, suffix_sum);

    SubsetContext ctx = {
        .set = set,
        .suffix_sum = suffix_sum,
        .n = n,
        .target = target,
        .chosen = chosen,
        .count = 0,
    };

    printf("======================================================================\n");
    printf("Question 12: Sum of Subsets (Backtracking, Target = 27)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Set S (n = %zu) : ", n);
    print_set(set, n);
    printf("\n");
    printf("  Target Sum     : %d\n", target);
    printf("  Total Set Sum  : %d\n", suffix_sum[0]);
    printf("Output:\n");

    sum_of_subsets(&ctx, 0, 0, 0);

    printf("  Total Valid Subsets : %zu found\n", ctx.count);
    printf("Complexity:\n");
    printf("  Time  : O(2^n) worst-case (with suffix-sum pruning)\n");
    printf("  Space : O(n) auxiliary (recursion stack, suffix sums, subset buffer)\n");
    printf("======================================================================\n");

    return 0;
}
