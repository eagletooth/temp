#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8

int board[N];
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
    printf("Solution %d:\n", solutions);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c%c", board[i] == j ? 'Q' : '.', j == N - 1 ? '\n' : ' ');
        }
    }
    printf("\n");
}

void solve(int row) {
    if (row == N) {
        solutions++;
        if (solutions <= 2) {
            printBoard();
        }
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

    double ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
    printf("Total solutions: %d (showing 2)\n", solutions);
    printf("Execution time: %.4f ms\n", ms);
    printf("Time Complexity: O(N!) | Space Complexity: O(N)\n");
    return 0;
}
