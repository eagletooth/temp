#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

enum {
    NUM_VERTICES = 4
};

typedef struct {
    size_t u;
    size_t v;
} Edge;

typedef struct {
    size_t num_vertices;
    const char *labels;
    int adj[NUM_VERTICES][NUM_VERTICES];
} Graph;

typedef struct {
    const Graph *graph;
    size_t start;
    size_t path[NUM_VERTICES];
    bool visited[NUM_VERTICES];
    size_t cycle_count;
} HamiltonianContext;

static void init_graph(Graph *graph,
                       size_t num_vertices,
                       const char *labels,
                       const Edge *edges,
                       size_t num_edges) {
    graph->num_vertices = num_vertices;
    graph->labels = labels;

    for (size_t i = 0; i < num_vertices; ++i) {
        for (size_t j = 0; j < num_vertices; ++j) {
            graph->adj[i][j] = 0;
        }
    }

    for (size_t i = 0; i < num_edges; ++i) {
        size_t u = edges[i].u;
        size_t v = edges[i].v;
        graph->adj[u][v] = 1;
        graph->adj[v][u] = 1;
    }
}

static void print_vertices(const char *labels, size_t num_vertices) {
    for (size_t i = 0; i < num_vertices; ++i) {
        printf("%c", labels[i]);
        if (i + 1 < num_vertices) {
            printf(", ");
        }
    }
}

static void print_edges(const char *labels, const Edge *edges, size_t num_edges) {
    for (size_t i = 0; i < num_edges; ++i) {
        printf("(%c,%c)", labels[edges[i].u], labels[edges[i].v]);
        if (i + 1 < num_edges) {
            printf(", ");
        }
    }
}

static void print_cycle(const Graph *graph, const size_t *path, size_t start) {
    for (size_t i = 0; i < graph->num_vertices; ++i) {
        printf("%c -> ", graph->labels[path[i]]);
    }
    printf("%c", graph->labels[start]);
}

static bool is_safe_next(const HamiltonianContext *ctx, size_t pos, size_t candidate) {
    size_t prev = ctx->path[pos - 1];
    return !ctx->visited[candidate] && ctx->graph->adj[prev][candidate] == 1;
}

static void backtrack_hamiltonian(HamiltonianContext *ctx, size_t pos) {
    if (pos == ctx->graph->num_vertices) {
        size_t last = ctx->path[pos - 1];
        if (ctx->graph->adj[last][ctx->start] == 1) {
            ctx->cycle_count += 1;
            printf("  Cycle %-8zu: ", ctx->cycle_count);
            print_cycle(ctx->graph, ctx->path, ctx->start);
            printf("\n");
        }
        return;
    }

    for (size_t v = 0; v < ctx->graph->num_vertices; ++v) {
        if (is_safe_next(ctx, pos, v)) {
            ctx->path[pos] = v;
            ctx->visited[v] = true;
            backtrack_hamiltonian(ctx, pos + 1);
            ctx->visited[v] = false;
        }
    }
}

static size_t find_hamiltonian_cycles(const Graph *graph, size_t start) {
    HamiltonianContext ctx = {
        .graph = graph,
        .start = start,
        .path = {0},
        .visited = {false},
        .cycle_count = 0
    };

    ctx.path[0] = start;
    ctx.visited[start] = true;
    backtrack_hamiltonian(&ctx, 1);

    return ctx.cycle_count;
}

int main(void) {
    const char labels[NUM_VERTICES] = {'A', 'B', 'C', 'D'};
    const Edge edges[] = {
        {0, 1}, /* (A,B) */
        {1, 2}, /* (B,C) */
        {2, 3}, /* (C,D) */
        {3, 0}, /* (D,A) */
        {0, 2}  /* (A,C) */
    };
    const size_t num_edges = sizeof(edges) / sizeof(edges[0]);
    const size_t start_vertex = 0; /* A */

    Graph graph;
    init_graph(&graph, NUM_VERTICES, labels, edges, num_edges);

    printf("======================================================================\n");
    printf("Question 19: Hamiltonian Cycles (V = 4, E = 5, Diagonal A-C)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Vertices (V=%d): ", NUM_VERTICES);
    print_vertices(labels, NUM_VERTICES);
    printf("\n");
    printf("  Edges (E=%zu)   : ", num_edges);
    print_edges(labels, edges, num_edges);
    printf("\n");
    printf("  Start Vertex  : %c\n", labels[start_vertex]);
    printf("Output:\n");
    size_t total_cycles = find_hamiltonian_cycles(&graph, start_vertex);
    printf("  Total Cycles  : %zu found\n", total_cycles);
    printf("Complexity:\n");
    printf("  Time  : O(V!) worst case (backtracking over (V-1)! vertex permutations)\n");
    printf("  Space : O(V) auxiliary (recursion stack, path buffer, visited array)\n");
    printf("======================================================================\n");

    return 0;
}
