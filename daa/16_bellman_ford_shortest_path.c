#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define NUM_VERTICES 5
#define NUM_UNDIRECTED_EDGES 6
#define NUM_DIRECTED_EDGES (NUM_UNDIRECTED_EDGES * 2)
#define NO_PARENT (-1)

typedef struct {
    size_t u;
    size_t v;
    int weight;
} Edge;

static void build_directed_edges(const Edge *undirected, size_t undirected_count,
                                 Edge *directed) {
    for (size_t i = 0; i < undirected_count; ++i) {
        directed[2 * i] = undirected[i];
        directed[2 * i + 1] = (Edge){
            .u = undirected[i].v,
            .v = undirected[i].u,
            .weight = undirected[i].weight
        };
    }
}

static bool can_relax(const Edge *edge, const int *dist, int *new_dist) {
    if (dist[edge->u] == INT_MAX) {
        return false;
    }
    if (edge->weight > 0 && dist[edge->u] > INT_MAX - edge->weight) {
        return false;
    }
    int candidate = dist[edge->u] + edge->weight;
    if (candidate < dist[edge->v]) {
        *new_dist = candidate;
        return true;
    }
    return false;
}

static void relax_edge(const Edge *edge, int *dist, int *parent) {
    int candidate = 0;
    if (can_relax(edge, dist, &candidate)) {
        dist[edge->v] = candidate;
        parent[edge->v] = (int)edge->u;
    }
}

static bool bellman_ford(size_t num_vertices, const Edge *edges, size_t num_edges,
                         size_t source, int *dist, int *parent) {
    for (size_t i = 0; i < num_vertices; ++i) {
        dist[i] = INT_MAX;
        parent[i] = NO_PARENT;
    }
    dist[source] = 0;

    for (size_t pass = 0; pass + 1 < num_vertices; ++pass) {
        for (size_t e = 0; e < num_edges; ++e) {
            relax_edge(&edges[e], dist, parent);
        }
    }

    int unused_candidate = 0;
    for (size_t e = 0; e < num_edges; ++e) {
        if (can_relax(&edges[e], dist, &unused_candidate)) {
            return true;
        }
    }
    return false;
}

static void print_path(const int *parent, const char *labels, size_t target) {
    size_t stack[NUM_VERTICES];
    size_t len = 0;
    int current = (int)target;

    while (current != NO_PARENT && len < NUM_VERTICES) {
        stack[len++] = (size_t)current;
        current = parent[current];
    }

    for (size_t i = len; i > 0; --i) {
        printf("%c", labels[stack[i - 1]]);
        if (i > 1) {
            printf(" -> ");
        }
    }
}

static void print_undirected_edges(const Edge *edges, size_t count,
                                   const char *labels) {
    for (size_t i = 0; i < count; ++i) {
        printf("(%c,%c,%d)", labels[edges[i].u], labels[edges[i].v], edges[i].weight);
        if (i + 1 < count) {
            printf(", ");
        }
    }
}

int main(void) {
    const char labels[NUM_VERTICES] = {'A', 'B', 'C', 'D', 'E'};
    const size_t source = 0;
    const Edge undirected_edges[NUM_UNDIRECTED_EDGES] = {
        {0, 1, 4}, /* (A, B, 4) */
        {0, 4, 7}, /* (A, E, 7) */
        {1, 2, 3}, /* (B, C, 3) */
        {1, 3, 8}, /* (B, D, 8) */
        {2, 3, 5}, /* (C, D, 5) */
        {3, 4, 6}  /* (D, E, 6) */
    };

    Edge directed_edges[NUM_DIRECTED_EDGES];
    build_directed_edges(undirected_edges, NUM_UNDIRECTED_EDGES, directed_edges);

    int dist[NUM_VERTICES];
    int parent[NUM_VERTICES];
    bool has_negative_cycle = bellman_ford(NUM_VERTICES, directed_edges,
                                           NUM_DIRECTED_EDGES, source, dist, parent);

    printf("======================================================================\n");
    printf("Question 16: Route Optimization (Bellman-Ford Algorithm)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Vertices (V = %d) : ", NUM_VERTICES);
    for (size_t i = 0; i < NUM_VERTICES; ++i) {
        printf("%c%s", labels[i], (i + 1 < NUM_VERTICES) ? ", " : "\n");
    }
    printf("  Source           : %c\n", labels[source]);
    printf("  Undirected Edges : ");
    print_undirected_edges(undirected_edges, NUM_UNDIRECTED_EDGES, labels);
    printf("\n");
    printf("  Directed Edges E : %d (bidirectional modeling of %d undirected edges)\n",
           NUM_DIRECTED_EDGES, NUM_UNDIRECTED_EDGES);

    printf("Output:\n");
    printf("  Negative Cycle Detected : %s\n", has_negative_cycle ? "Yes" : "No");
    if (!has_negative_cycle) {
        printf("  Shortest Distances & Paths from Source %c:\n", labels[source]);
        for (size_t i = 0; i < NUM_VERTICES; ++i) {
            if (dist[i] == INT_MAX) {
                printf("    %c -> %c : Distance = INF, Path = Unreachable\n",
                       labels[source], labels[i]);
            } else {
                printf("    %c -> %c : Distance = %2d, Path = ",
                       labels[source], labels[i], dist[i]);
                print_path(parent, labels, i);
                printf("\n");
            }
        }
    }

    printf("Complexity:\n");
    printf("  Time  : O(V * E)\n");
    printf("  Space : O(V + E)\n");
    printf("======================================================================\n");

    return 0;
}
