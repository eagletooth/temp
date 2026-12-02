#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 4

int board[4];
int solutions = 0;

int isSafe(int row, int col) {
    for (int i = 0; i < row; i++) {
        if (board[i] == col || abs(board[i] - col) == row - i) {
            return 0;
        }
    }
    return 1;
}

void printBoard(void) {
    printf("Solution %d:\n", ++solutions);
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            printf("%c%c", (board[r] == c) ? 'Q' : '.', (c < N - 1) ? ' ' : '\n');
        }
    }
    printf("\n");
}

void solve(int row) {
    if (row == N) {
        printBoard();
        return;
    }
    for (int col = 0; col < N; col++) {
        if (isSafe(row, col)) {
            board[row] = col;
            solve(row + 1);
        }
    }
}

int main(void) {
    clock_t start = clock();
    solve(0);
    clock_t end = clock();

    double elapsed_ms = ((double)(end - start) * 1000.0) / CLOCKS_PER_SEC;
    printf("Total solutions: %d\n", solutions);
    printf("Execution time: %.6f ms\n", elapsed_ms);
    printf("Time Complexity: O(N!) | Space Complexity: O(N)\n");
    return 0;
}
