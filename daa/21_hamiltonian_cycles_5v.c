#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define NUM_VERTICES 5
#define NUM_EDGES 6

typedef struct {
    size_t u;
    size_t v;
} Edge;

typedef struct {
    const char *names;
    bool adj[NUM_VERTICES][NUM_VERTICES];
    size_t start;
    bool visited[NUM_VERTICES];
    size_t path[NUM_VERTICES + 1];
    size_t cycle_count;
} HamiltonianContext;

static void print_vertices(const char *names, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        printf("%c", names[i]);
        if (i + 1 < n) {
            printf(", ");
        }
    }
}

static void print_edges(const char *names, const Edge *edges, size_t m) {
    for (size_t i = 0; i < m; ++i) {
        printf("(%c,%c)", names[edges[i].u], names[edges[i].v]);
        if (i + 1 < m) {
            printf(", ");
        }
    }
}

static void print_cycle(const char *names, const size_t *path, size_t n) {
    for (size_t i = 0; i <= n; ++i) {
        printf("%c", names[path[i]]);
        if (i < n) {
            printf(" -> ");
        }
    }
}

static void init_graph(HamiltonianContext *ctx,
                       const Edge *edges,
                       size_t num_edges) {
    for (size_t i = 0; i < NUM_VERTICES; ++i) {
        ctx->visited[i] = false;
        for (size_t j = 0; j < NUM_VERTICES; ++j) {
            ctx->adj[i][j] = false;
        }
    }

    for (size_t i = 0; i < num_edges; ++i) {
        size_t u = edges[i].u;
        size_t v = edges[i].v;
        ctx->adj[u][v] = true;
        ctx->adj[v][u] = true;
    }
}

static void backtrack_hamiltonian(HamiltonianContext *ctx, size_t depth) {
    if (depth == NUM_VERTICES) {
        size_t last = ctx->path[NUM_VERTICES - 1];
        if (ctx->adj[last][ctx->start]) {
            ctx->path[NUM_VERTICES] = ctx->start;
            ctx->cycle_count += 1;
            printf("  Cycle %zu         : ", ctx->cycle_count);
            print_cycle(ctx->names, ctx->path, NUM_VERTICES);
            printf("\n");
        }
        return;
    }

    size_t prev = ctx->path[depth - 1];
    for (size_t next = 0; next < NUM_VERTICES; ++next) {
        if (!ctx->visited[next] && ctx->adj[prev][next]) {
            ctx->visited[next] = true;
            ctx->path[depth] = next;
            backtrack_hamiltonian(ctx, depth + 1);
            ctx->visited[next] = false;
        }
    }
}

static void find_hamiltonian_cycles(HamiltonianContext *ctx) {
    ctx->cycle_count = 0;
    ctx->visited[ctx->start] = true;
    ctx->path[0] = ctx->start;
    backtrack_hamiltonian(ctx, 1);
    ctx->visited[ctx->start] = false;
}

int main(void) {
    const char vertices[NUM_VERTICES] = {'A', 'B', 'C', 'D', 'E'};
    const Edge edges[NUM_EDGES] = {
        {0, 1}, /* (A, B) */
        {1, 2}, /* (B, C) */
        {2, 3}, /* (C, D) */
        {3, 4}, /* (D, E) */
        {4, 0}, /* (E, A) */
        {0, 2}  /* (A, C) */
    };

    HamiltonianContext ctx = {
        .names = vertices,
        .start = 0,
        .cycle_count = 0
    };
    init_graph(&ctx, edges, NUM_EDGES);

    printf("======================================================================\n");
    printf("Question 21: Hamiltonian Cycles (V = 5, E = 6, Chord A-C)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Vertices (V = %d): ", NUM_VERTICES);
    print_vertices(vertices, NUM_VERTICES);
    printf("\n");
    printf("  Start Vertex    : %c\n", vertices[ctx.start]);
    printf("  Edges (E = %d)   : ", NUM_EDGES);
    print_edges(vertices, edges, NUM_EDGES);
    printf("\n");
    printf("Output:\n");
    find_hamiltonian_cycles(&ctx);
    printf("  Total Cycles    : %zu found\n", ctx.cycle_count);
    printf("Complexity:\n");
    printf("  Time  : O(V!) worst case (backtracking over vertex permutations from %c)\n",
           vertices[ctx.start]);
    printf("  Space : O(V) auxiliary (recursion stack, path buffer, visited flags)\n");
    printf("======================================================================\n");

    return 0;
}
