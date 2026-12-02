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
    int adj[NUM_VERTICES][NUM_VERTICES];
    size_t path[NUM_VERTICES];
    bool visited[NUM_VERTICES];
    size_t start_vertex;
    size_t cycle_count;
} HamiltonianContext;

static const char VERTEX_LABELS[NUM_VERTICES] = {'A', 'B', 'C', 'D'};

static void add_undirected_edge(int adj[NUM_VERTICES][NUM_VERTICES], size_t u, size_t v) {
    adj[u][v] = 1;
    adj[v][u] = 1;
}

static void init_context(HamiltonianContext *ctx,
                         const Edge *edges,
                         size_t edge_count,
                         size_t start_vertex) {
    for (size_t i = 0; i < NUM_VERTICES; ++i) {
        ctx->visited[i] = false;
        ctx->path[i] = 0;
        for (size_t j = 0; j < NUM_VERTICES; ++j) {
            ctx->adj[i][j] = 0;
        }
    }

    for (size_t i = 0; i < edge_count; ++i) {
        add_undirected_edge(ctx->adj, edges[i].u, edges[i].v);
    }

    ctx->start_vertex = start_vertex;
    ctx->path[0] = start_vertex;
    ctx->visited[start_vertex] = true;
    ctx->cycle_count = 0;
}

static void print_cycle(const size_t *path, size_t n, size_t start_vertex) {
    for (size_t i = 0; i < n; ++i) {
        printf("%c -> ", VERTEX_LABELS[path[i]]);
    }
    printf("%c\n", VERTEX_LABELS[start_vertex]);
}

static void print_edges(const Edge *edges, size_t edge_count) {
    for (size_t i = 0; i < edge_count; ++i) {
        printf("(%c, %c)", VERTEX_LABELS[edges[i].u], VERTEX_LABELS[edges[i].v]);
        if (i + 1 < edge_count) {
            printf(", ");
        }
    }
}

static bool is_valid_next_vertex(const HamiltonianContext *ctx, size_t pos, size_t candidate) {
    size_t prev_vertex = ctx->path[pos - 1];
    return !ctx->visited[candidate] && ctx->adj[prev_vertex][candidate] == 1;
}

static void backtrack_hamiltonian(HamiltonianContext *ctx, size_t pos) {
    if (pos == NUM_VERTICES) {
        size_t last_vertex = ctx->path[NUM_VERTICES - 1];
        if (ctx->adj[last_vertex][ctx->start_vertex] == 1) {
            ctx->cycle_count += 1;
            printf("  Cycle %zu         : ", ctx->cycle_count);
            print_cycle(ctx->path, NUM_VERTICES, ctx->start_vertex);
        }
        return;
    }

    for (size_t v = 0; v < NUM_VERTICES; ++v) {
        if (is_valid_next_vertex(ctx, pos, v)) {
            ctx->path[pos] = v;
            ctx->visited[v] = true;
            backtrack_hamiltonian(ctx, pos + 1);
            ctx->visited[v] = false;
        }
    }
}

int main(void) {
    const Edge edges[] = {
        {0, 1}, /* (A, B) */
        {0, 3}, /* (A, D) */
        {3, 2}, /* (D, C) */
        {0, 2}, /* (A, C) */
        {1, 3}  /* (B, D) */
    };
    const size_t edge_count = sizeof(edges) / sizeof(edges[0]);
    const size_t start_vertex = 0; /* A */

    HamiltonianContext ctx;
    init_context(&ctx, edges, edge_count, start_vertex);

    printf("======================================================================\n");
    printf("Question 20: Hamiltonian Cycles (V = 4, E = 5, Diagonals A-C & B-D)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Vertices (V = %d): A, B, C, D\n", NUM_VERTICES);
    printf("  Start Vertex    : %c\n", VERTEX_LABELS[start_vertex]);
    printf("  Edges (E = %zu)   : ", edge_count);
    print_edges(edges, edge_count);
    printf(" [no B-C]\n");
    printf("Output:\n");
    backtrack_hamiltonian(&ctx, 1);
    printf("  Total Cycles    : %zu found\n", ctx.cycle_count);
    printf("Complexity:\n");
    printf("  Time  : O(V!) worst case (backtracking over vertex permutations)\n");
    printf("  Space : O(V) auxiliary (recursion stack, path, and visited array)\n");
    printf("======================================================================\n");

    return 0;
}
