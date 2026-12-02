#include <stddef.h>
#include <stdio.h>

typedef struct {
    const int *set;
    size_t n;
    int target;
    const int *suffix_sum;
    int *current_subset;
    size_t solution_count;
} SubsetSearchContext;

static void print_set(const int *arr, size_t len) {
    printf("{");
    for (size_t i = 0; i < len; ++i) {
        printf("%d", arr[i]);
        if (i + 1 < len) {
            printf(", ");
        }
    }
    printf("}");
}

static int compute_subset_sum(const int *arr, size_t len) {
    int sum = 0;
    for (size_t i = 0; i < len; ++i) {
        sum += arr[i];
    }
    return sum;
}

static void build_suffix_sums(const int *set, size_t n, int *suffix_sum) {
    suffix_sum[n] = 0;
    for (size_t i = n; i > 0; --i) {
        suffix_sum[i - 1] = suffix_sum[i] + set[i - 1];
    }
}

static void backtrack_subsets(SubsetSearchContext *ctx,
                              size_t idx,
                              size_t subset_len,
                              int current_sum) {
    if (current_sum == ctx->target) {
        ctx->solution_count += 1;
        printf("  Subset %zu      : ", ctx->solution_count);
        print_set(ctx->current_subset, subset_len);
        printf(" (Sum = %d)\n", compute_subset_sum(ctx->current_subset, subset_len));
        return;
    }

    if (idx == ctx->n) {
        return;
    }

    /* Suffix-sum pruning: remaining elements cannot reach the target sum. */
    if (current_sum + ctx->suffix_sum[idx] < ctx->target) {
        return;
    }

    /* Include branch: explore set[idx] if it does not exceed the target. */
    if (current_sum + ctx->set[idx] <= ctx->target) {
        ctx->current_subset[subset_len] = ctx->set[idx];
        backtrack_subsets(ctx, idx + 1, subset_len + 1, current_sum + ctx->set[idx]);
    }

    /* Exclude branch: explore without set[idx] only if suffix can still reach target. */
    if (current_sum + ctx->suffix_sum[idx + 1] >= ctx->target) {
        backtrack_subsets(ctx, idx + 1, subset_len, current_sum);
    }
}

int main(void) {
    const int set[] = {5, 10, 12, 13, 15, 18};
    const size_t n = sizeof(set) / sizeof(set[0]);
    const int target = 30;

    int suffix_sum[(sizeof(set) / sizeof(set[0])) + 1];
    int current_subset[sizeof(set) / sizeof(set[0])];

    build_suffix_sums(set, n, suffix_sum);

    SubsetSearchContext ctx = {
        .set = set,
        .n = n,
        .target = target,
        .suffix_sum = suffix_sum,
        .current_subset = current_subset,
        .solution_count = 0
    };

    printf("======================================================================\n");
    printf("Question 11: Sum of Subsets (Backtracking, Target = 30)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Set S (n = %zu) : ", n);
    print_set(set, n);
    printf("\n");
    printf("  Target Sum    : %d\n", target);
    printf("Output:\n");
    backtrack_subsets(&ctx, 0, 0, 0);
    printf("  Total Subsets : %zu found\n", ctx.solution_count);
    printf("Complexity:\n");
    printf("  Time  : O(2^n) worst case (pruned via suffix-sum bounds)\n");
    printf("  Space : O(n) auxiliary (recursion stack, subset buffer, suffix sums)\n");
    printf("======================================================================\n");

    return 0;
}
