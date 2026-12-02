#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <time.h>

enum {
    BOARD_SIZE = 4,
    MAX_SOLUTIONS = 16
};

typedef struct {
    int board[BOARD_SIZE];
    int solutions[MAX_SOLUTIONS][BOARD_SIZE];
    size_t solution_count;
} NQueensContext;

static void init_context(NQueensContext *ctx) {
    for (int row = 0; row < BOARD_SIZE; ++row) {
        ctx->board[row] = -1;
    }
    ctx->solution_count = 0;
}

/* Returns true if placing a queen at (row, col) conflicts with no prior queen. */
static bool is_safe(const int board[BOARD_SIZE], int row, int col) {
    for (int prev_row = 0; prev_row < row; ++prev_row) {
        int placed_col = board[prev_row];
        int col_diff = placed_col - col;
        if (col_diff < 0) {
            col_diff = -col_diff;
        }
        int row_diff = row - prev_row;

        if (placed_col == col || col_diff == row_diff) {
            return false;
        }
    }
    return true;
}

static void record_solution(NQueensContext *ctx) {
    if (ctx->solution_count < MAX_SOLUTIONS) {
        for (int row = 0; row < BOARD_SIZE; ++row) {
            ctx->solutions[ctx->solution_count][row] = ctx->board[row];
        }
    }
    ctx->solution_count += 1;
}

/* Explores queen placements row by row using basic backtracking. */
static void solve_n_queens(NQueensContext *ctx, int row) {
    if (row == BOARD_SIZE) {
        record_solution(ctx);
        return;
    }

    for (int col = 0; col < BOARD_SIZE; ++col) {
        if (is_safe(ctx->board, row, col)) {
            ctx->board[row] = col;
            solve_n_queens(ctx, row + 1);
            ctx->board[row] = -1;
        }
    }
}

static void print_column_vector(const int cols[BOARD_SIZE], int index_offset) {
    printf("[");
    for (int row = 0; row < BOARD_SIZE; ++row) {
        printf("%d", cols[row] + index_offset);
        if (row + 1 < BOARD_SIZE) {
            printf(", ");
        }
    }
    printf("]");
}

static void print_board(const int cols[BOARD_SIZE]) {
    for (int row = 0; row < BOARD_SIZE; ++row) {
        printf("      ");
        for (int col = 0; col < BOARD_SIZE; ++col) {
            printf("%c", (cols[row] == col) ? 'Q' : '.');
            if (col + 1 < BOARD_SIZE) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

static void print_solutions(const NQueensContext *ctx) {
    size_t display_count = (ctx->solution_count < MAX_SOLUTIONS)
                               ? ctx->solution_count
                               : (size_t)MAX_SOLUTIONS;

    for (size_t idx = 0; idx < display_count; ++idx) {
        printf("\n  Solution %zu:\n", idx + 1);
        printf("    Column Vector : ");
        print_column_vector(ctx->solutions[idx], 0);
        printf(" (1-based: ");
        print_column_vector(ctx->solutions[idx], 1);
        printf(")\n");
        printf("    Board         :\n");
        print_board(ctx->solutions[idx]);
    }
}

int main(void) {
    NQueensContext ctx;
    init_context(&ctx);

    clock_t start_time = clock();
    solve_n_queens(&ctx, 0);
    clock_t end_time = clock();

    double elapsed_ms = ((double)(end_time - start_time) * 1000.0) /
                        (double)CLOCKS_PER_SEC;

    printf("======================================================================\n");
    printf("Question 17: N-Queens Problem (4 x 4, Basic Backtracking)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Board Size (N)  : %d x %d\n", BOARD_SIZE, BOARD_SIZE);
    printf("  Number of Queens: %d\n", BOARD_SIZE);
    printf("Output:\n");
    printf("  Total Solutions : %zu\n", ctx.solution_count);
    printf("  Execution Time  : %.6f ms\n", elapsed_ms);
    print_solutions(&ctx);
    printf("Complexity:\n");
    printf("  Time  : O(N!) worst case (backtracking with row-wise placement)\n");
    printf("  Space : O(N) auxiliary (column array of size N and recursion stack)\n");
    printf("======================================================================\n");

    return 0;
}
