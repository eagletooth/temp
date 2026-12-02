#include <stdbool.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 8
#define MAX_DISPLAY_SOLUTIONS 2

typedef struct {
    int queens[BOARD_SIZE];
    int saved_solutions[MAX_DISPLAY_SOLUTIONS][BOARD_SIZE];
    size_t saved_count;
    size_t total_solutions;
} NQueensContext;

static bool is_safe(const int queens[BOARD_SIZE], int row, int col) {
    for (int prev_row = 0; prev_row < row; ++prev_row) {
        int prev_col = queens[prev_row];
        int row_diff = row - prev_row;
        int col_diff = (col > prev_col) ? (col - prev_col) : (prev_col - col);

        if (prev_col == col || col_diff == row_diff) {
            return false;
        }
    }
    return true;
}

static void record_solution(NQueensContext *ctx) {
    if (ctx->saved_count < MAX_DISPLAY_SOLUTIONS) {
        for (int row = 0; row < BOARD_SIZE; ++row) {
            ctx->saved_solutions[ctx->saved_count][row] = ctx->queens[row];
        }
        ctx->saved_count += 1;
    }
    ctx->total_solutions += 1;
}

static void solve_n_queens(NQueensContext *ctx, int row) {
    if (row == BOARD_SIZE) {
        record_solution(ctx);
        return;
    }

    for (int col = 0; col < BOARD_SIZE; ++col) {
        if (is_safe(ctx->queens, row, col)) {
            ctx->queens[row] = col;
            solve_n_queens(ctx, row + 1);
        }
    }
}

static void print_column_vector(const int solution[BOARD_SIZE]) {
    printf("[");
    for (int row = 0; row < BOARD_SIZE; ++row) {
        printf("%d", solution[row] + 1);
        if (row + 1 < BOARD_SIZE) {
            printf(", ");
        }
    }
    printf("]");
}

static void print_board(const int solution[BOARD_SIZE]) {
    for (int row = 0; row < BOARD_SIZE; ++row) {
        printf("    ");
        for (int col = 0; col < BOARD_SIZE; ++col) {
            putchar(solution[row] == col ? 'Q' : '.');
            if (col + 1 < BOARD_SIZE) {
                putchar(' ');
            }
        }
        putchar('\n');
    }
}

int main(void) {
    NQueensContext ctx = {0};

    clock_t start_time = clock();
    solve_n_queens(&ctx, 0);
    clock_t end_time = clock();

    double elapsed_ms = ((double)(end_time - start_time) * 1000.0) / (double)CLOCKS_PER_SEC;

    printf("======================================================================\n");
    printf("Question 18: N-Queens Problem (8 x 8, Basic Backtracking)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Board Size (N)      : %d (%d x %d chessboard, %d queens)\n",
           BOARD_SIZE, BOARD_SIZE, BOARD_SIZE, BOARD_SIZE);
    printf("  Display Limit       : First %d valid combinations\n", MAX_DISPLAY_SOLUTIONS);
    printf("Output:\n");
    printf("  Total Valid Sols    : %zu\n", ctx.total_solutions);
    printf("  Execution Time      : %.4f ms\n", elapsed_ms);

    for (size_t i = 0; i < ctx.saved_count; ++i) {
        printf("  Solution %zu (1-based column vector) : ", i + 1);
        print_column_vector(ctx.saved_solutions[i]);
        printf("\n");
        print_board(ctx.saved_solutions[i]);
    }

    printf("Complexity:\n");
    printf("  Time  : O(N!) worst-case backtracking search\n");
    printf("  Space : O(N) auxiliary (queen column array and recursion stack)\n");
    printf("======================================================================\n");

    return 0;
}
