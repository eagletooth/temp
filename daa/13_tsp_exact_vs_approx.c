#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_CITIES 4

typedef struct {
    size_t tour[NUM_CITIES + 1];
    int cost;
} TspResult;

static void print_tour(const char names[NUM_CITIES],
                       const size_t tour[NUM_CITIES + 1],
                       size_t n) {
    for (size_t i = 0; i <= n; ++i) {
        printf("%c", names[tour[i]]);
        if (i < n) {
            printf(" -> ");
        }
    }
}

static void print_matrix(const char names[NUM_CITIES],
                         const int dist[NUM_CITIES][NUM_CITIES],
                         size_t n) {
    printf("  Distance Matrix:\n");
    printf("       ");
    for (size_t j = 0; j < n; ++j) {
        printf("%4c", names[j]);
    }
    printf("\n");
    for (size_t i = 0; i < n; ++i) {
        printf("    %c :", names[i]);
        for (size_t j = 0; j < n; ++j) {
            printf("%4d", dist[i][j]);
        }
        printf("\n");
    }
}

static void tsp_backtrack(const int dist[NUM_CITIES][NUM_CITIES],
                          size_t n,
                          size_t start,
                          size_t depth,
                          int current_cost,
                          bool visited[NUM_CITIES],
                          size_t current_tour[NUM_CITIES + 1],
                          TspResult *best) {
    if (depth == n) {
        int return_edge = dist[current_tour[n - 1]][start];
        if (return_edge > 0) {
            int total_cost = current_cost + return_edge;
            if (total_cost < best->cost) {
                best->cost = total_cost;
                for (size_t i = 0; i < n; ++i) {
                    best->tour[i] = current_tour[i];
                }
                best->tour[n] = start;
            }
        }
        return;
    }

    size_t prev = current_tour[depth - 1];
    for (size_t next = 0; next < n; ++next) {
        if (!visited[next] && dist[prev][next] > 0) {
            visited[next] = true;
            current_tour[depth] = next;
            tsp_backtrack(dist, n, start, depth + 1,
                          current_cost + dist[prev][next],
                          visited, current_tour, best);
            visited[next] = false;
        }
    }
}

static TspResult solve_tsp_exact(const int dist[NUM_CITIES][NUM_CITIES],
                                 size_t n,
                                 size_t start) {
    TspResult best;
    best.cost = INT_MAX;
    for (size_t i = 0; i <= n; ++i) {
        best.tour[i] = start;
    }

    bool visited[NUM_CITIES] = {false};
    size_t current_tour[NUM_CITIES + 1] = {0};

    visited[start] = true;
    current_tour[0] = start;

    tsp_backtrack(dist, n, start, 1, 0, visited, current_tour, &best);
    return best;
}

static TspResult solve_tsp_nearest_neighbour(const int dist[NUM_CITIES][NUM_CITIES],
                                             size_t n,
                                             size_t start) {
    TspResult approx;
    approx.cost = 0;

    bool visited[NUM_CITIES] = {false};
    size_t current = start;
    visited[current] = true;
    approx.tour[0] = current;

    for (size_t step = 1; step < n; ++step) {
        size_t nearest = n;
        int min_dist = INT_MAX;

        for (size_t candidate = 0; candidate < n; ++candidate) {
            if (!visited[candidate] && dist[current][candidate] > 0 &&
                dist[current][candidate] < min_dist) {
                min_dist = dist[current][candidate];
                nearest = candidate;
            }
        }

        if (nearest == n) {
            approx.cost = INT_MAX;
            return approx;
        }

        visited[nearest] = true;
        approx.tour[step] = nearest;
        approx.cost += min_dist;
        current = nearest;
    }

    if (dist[current][start] <= 0) {
        approx.cost = INT_MAX;
        return approx;
    }

    approx.cost += dist[current][start];
    approx.tour[n] = start;
    return approx;
}

int main(void) {
    const char cities[NUM_CITIES] = {'A', 'B', 'C', 'D'};
    const int dist[NUM_CITIES][NUM_CITIES] = {
        /* A   B   C   D */
        {  0, 10, 15, 12}, /* A */
        { 10,  0, 11, 18}, /* B */
        { 15, 11,  0, 25}, /* C */
        { 12, 18, 25,  0}  /* D */
    };
    const size_t start = 0;

    const TspResult exact = solve_tsp_exact(dist, NUM_CITIES, start);
    const TspResult approx = solve_tsp_nearest_neighbour(dist, NUM_CITIES, start);

    const int abs_error = abs(approx.cost - exact.cost);
    const double rel_error_pct =
        (exact.cost > 0) ? ((double)abs_error / (double)exact.cost) * 100.0 : 0.0;

    printf("======================================================================\n");
    printf("Question 13: TSP (Exact vs Nearest Neighbour Approximation)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Cities (n = %d) : A, B, C, D (Start: %c)\n", NUM_CITIES, cities[start]);
    printf("  Edges          : A-B:10, B-C:11, C-D:25, D-A:12, A-C:15, B-D:18\n");
    print_matrix(cities, dist, NUM_CITIES);
    printf("Output:\n");
    printf("  Exact Optimal Tour     : ");
    print_tour(cities, exact.tour, NUM_CITIES);
    printf(" (cost = %d)\n", exact.cost);
    printf("  Nearest Neighbour Tour : ");
    print_tour(cities, approx.tour, NUM_CITIES);
    printf(" (cost = %d)\n", approx.cost);
    printf("  Absolute Error         : %d\n", abs_error);
    printf("  Relative Error         : %.2f%%\n", rel_error_pct);
    printf("Complexity:\n");
    printf("  Time  : Exact O((n - 1)!) [O(n!)], Nearest Neighbour O(n^2)\n");
    printf("  Space : Exact O(n), Nearest Neighbour O(n)\n");
    printf("======================================================================\n");

    return 0;
}
