#include <limits.h>
#include <stdio.h>

#define N 5

static int dist[N][N] = {
    {0, 10, 35, 25, 20},
    {10, 0, 25, 20, 30},
    {35, 25, 0, 30, 15},
    {25, 20, 30, 0, 15},
    {20, 30, 15, 15, 0}
};

static int visited[N], curTour[N + 1], bestTour[N + 1], bestCost = INT_MAX;

static void tspExact(int pos, int count, int cost) {
    if (count == N) {
        int total = cost + dist[pos][0];
        if (total < bestCost) {
            bestCost = total;
            for (int i = 0; i < N; i++) bestTour[i] = curTour[i];
            bestTour[N] = 0;
        }
        return;
    }
    for (int next = 0; next < N; next++) {
        if (!visited[next] && dist[pos][next] > 0) {
            visited[next] = 1;
            curTour[count] = next;
            tspExact(next, count + 1, cost + dist[pos][next]);
            visited[next] = 0;
        }
    }
}

static int tspNearestNeighbour(int tour[N + 1]) {
    int vis[N] = {1}, cur = 0, cost = 0;
    tour[0] = 0;
    for (int step = 1; step < N; step++) {
        int bestNext = -1, minW = INT_MAX;
        for (int j = 0; j < N; j++) {
            if (!vis[j] && dist[cur][j] > 0 && dist[cur][j] < minW) {
                minW = dist[cur][j];
                bestNext = j;
            }
        }
        vis[bestNext] = 1;
        tour[step] = bestNext;
        cost += minW;
        cur = bestNext;
    }
    tour[N] = 0;
    return cost + dist[cur][0];
}

static void printTour(const char *label, const int tour[N + 1], int cost) {
    printf("%s: ", label);
    for (int i = 0; i <= N; i++)
        printf("%c%s", 'A' + tour[i], i < N ? " -> " : "");
    printf(" (Cost: %d)\n", cost);
}

int main(void) {
    visited[0] = 1;
    curTour[0] = 0;
    tspExact(0, 1, 0);

    int nnTour[N + 1];
    int nnCost = tspNearestNeighbour(nnTour);
    int err = nnCost - bestCost;

    printTour("Optimal tour", bestTour, bestCost);
    printTour("Nearest Neighbour tour", nnTour, nnCost);
    printf("Approximation error: %d (%.2f%%)\n", err, 100.0 * err / bestCost);
    return 0;
}
