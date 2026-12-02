#include <limits.h>
#include <stdio.h>

#define N 4

void printTour(const char *label, const int tour[], int cost) {
    printf("%s: ", label);
    for (int i = 0; i <= N; i++) {
        printf("%c%s", 'A' + tour[i], i < N ? " -> " : "");
    }
    printf(" (Cost: %d)\n", cost);
}

void tspExact(int dist[4][4], int pos, int count, int cost,
              int visited[], int cur[], int bestTour[], int *bestCost) {
    if (count == N && dist[pos][0] > 0) {
        int total = cost + dist[pos][0];
        if (total < *bestCost) {
            *bestCost = total;
            for (int i = 0; i < N; i++) {
                bestTour[i] = cur[i];
            }
            bestTour[N] = 0;
        }
        return;
    }
    for (int next = 0; next < N; next++) {
        if (!visited[next] && dist[pos][next] > 0) {
            visited[next] = 1;
            cur[count] = next;
            tspExact(dist, next, count + 1, cost + dist[pos][next],
                     visited, cur, bestTour, bestCost);
            visited[next] = 0;
        }
    }
}

int tspNearestNeighbour(int dist[4][4], int tour[]) {
    int visited[N] = {1, 0, 0, 0};
    int cur = 0, total = 0;
    tour[0] = 0;
    for (int step = 1; step < N; step++) {
        int nearest = -1, minDist = INT_MAX;
        for (int j = 0; j < N; j++) {
            if (!visited[j] && dist[cur][j] > 0 && dist[cur][j] < minDist) {
                minDist = dist[cur][j];
                nearest = j;
            }
        }
        if (nearest == -1) return -1;
        visited[nearest] = 1;
        tour[step] = nearest;
        total += minDist;
        cur = nearest;
    }
    tour[N] = 0;
    return total + dist[cur][0];
}

int main(void) {
    int dist[4][4] = {
        { 0, 10, 15, 12},
        {10,  0, 11, 18},
        {15, 11,  0, 25},
        {12, 18, 25,  0}
    };
    int visited[N] = {1, 0, 0, 0}, cur[N + 1] = {0};
    int optTour[N + 1], nnTour[N + 1], optCost = INT_MAX;

    tspExact(dist, 0, 1, 0, visited, cur, optTour, &optCost);
    int nnCost = tspNearestNeighbour(dist, nnTour);
    int error = nnCost - optCost;

    printTour("Optimal tour", optTour, optCost);
    printTour("Nearest Neighbour tour", nnTour, nnCost);
    printf("Approximation error: %d (%.2f%%)\n", error, 100.0 * error / optCost);
    return 0;
}
