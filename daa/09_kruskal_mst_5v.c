#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define LINE_WIDTH 70

typedef struct {
    int u;
    int v;
    int weight;
} Edge;

typedef enum {
    EDGE_ACCEPTED = 0,
    EDGE_REJECTED_CYCLE,
    EDGE_SKIPPED_COMPLETE
} EdgeDecision;

typedef struct {
    int *parent;
    int *rank;
    size_t count;
} DisjointSet;

static void print_separator(void)
{
    for (int i = 0; i < LINE_WIDTH; ++i) {
        putchar('=');
    }
    putchar('\n');
}

static DisjointSet dsu_create(size_t count)
{
    DisjointSet dsu;
    dsu.count = count;
    dsu.parent = malloc(count * sizeof(int));
    dsu.rank = calloc(count, sizeof(int));
    if (dsu.parent == NULL || dsu.rank == NULL) {
        free(dsu.parent);
        free(dsu.rank);
        fprintf(stderr, "Error: memory allocation failed for DisjointSet.\n");
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < count; ++i) {
        dsu.parent[i] = (int)i;
    }
    return dsu;
}

static void dsu_destroy(DisjointSet *dsu)
{
    free(dsu->parent);
    free(dsu->rank);
    dsu->parent = NULL;
    dsu->rank = NULL;
    dsu->count = 0;
}

/* Find set representative with iterative two-pass path compression. */
static int dsu_find(DisjointSet *dsu, int x)
{
    int root = x;
    while (dsu->parent[root] != root) {
        root = dsu->parent[root];
    }
    while (dsu->parent[x] != root) {
        int next = dsu->parent[x];
        dsu->parent[x] = root;
        x = next;
    }
    return root;
}

/* Union by rank; returns false if a and b are already in the same component. */
static bool dsu_union(DisjointSet *dsu, int a, int b)
{
    int root_a = dsu_find(dsu, a);
    int root_b = dsu_find(dsu, b);
    if (root_a == root_b) {
        return false;
    }

    if (dsu->rank[root_a] < dsu->rank[root_b]) {
        dsu->parent[root_a] = root_b;
    } else if (dsu->rank[root_a] > dsu->rank[root_b]) {
        dsu->parent[root_b] = root_a;
    } else {
        dsu->parent[root_b] = root_a;
        dsu->rank[root_a]++;
    }
    return true;
}

/* Sort edges by weight ascending, breaking ties deterministically by endpoints. */
static int compare_edges_asc(const void *lhs, const void *rhs)
{
    const Edge *a = (const Edge *)lhs;
    const Edge *b = (const Edge *)rhs;

    if (a->weight != b->weight) {
        return (a->weight > b->weight) - (a->weight < b->weight);
    }
    if (a->u != b->u) {
        return (a->u > b->u) - (a->u < b->u);
    }
    return (a->v > b->v) - (a->v < b->v);
}

static const char *decision_label(EdgeDecision decision)
{
    switch (decision) {
    case EDGE_ACCEPTED:
        return "ACCEPTED (added to MST)";
    case EDGE_REJECTED_CYCLE:
        return "REJECTED (forms cycle)";
    case EDGE_SKIPPED_COMPLETE:
        return "SKIPPED  (MST complete)";
    default:
        return "UNKNOWN";
    }
}

static size_t kruskal_mst(size_t num_vertices, Edge edges[], size_t num_edges,
                          Edge mst_edges[], EdgeDecision decisions[], int *total_cost)
{
    qsort(edges, num_edges, sizeof(Edge), compare_edges_asc);

    DisjointSet dsu = dsu_create(num_vertices);
    size_t mst_count = 0;
    *total_cost = 0;

    for (size_t i = 0; i < num_edges; ++i) {
        if (mst_count + 1 == num_vertices) {
            decisions[i] = EDGE_SKIPPED_COMPLETE;
            continue;
        }
        if (dsu_union(&dsu, edges[i].u, edges[i].v)) {
            mst_edges[mst_count++] = edges[i];
            *total_cost += edges[i].weight;
            decisions[i] = EDGE_ACCEPTED;
        } else {
            decisions[i] = EDGE_REJECTED_CYCLE;
        }
    }

    dsu_destroy(&dsu);
    return mst_count;
}

static void print_input(const char vertices[], size_t num_vertices,
                        const Edge edges[], size_t num_edges)
{
    printf("Input:\n");
    printf("  Vertices (V = %zu) : ", num_vertices);
    for (size_t i = 0; i < num_vertices; ++i) {
        printf("%c%s", vertices[i], (i + 1 < num_vertices) ? ", " : "");
    }
    printf("\n");

    printf("  Edges    (E = %zu) : ", num_edges);
    for (size_t i = 0; i < num_edges; ++i) {
        printf("(%c,%c,%d)%s",
               vertices[edges[i].u],
               vertices[edges[i].v],
               edges[i].weight,
               (i + 1 < num_edges) ? ", " : "");
    }
    printf("\n");
}

static void print_output(const char vertices[], const Edge sorted_edges[],
                         const EdgeDecision decisions[], size_t num_edges,
                         const Edge mst_edges[], size_t mst_count, int total_cost)
{
    printf("Output:\n");
    printf("  Sorted Edges & DSU Decisions:\n");
    for (size_t i = 0; i < num_edges; ++i) {
        printf("    %c-%c : weight = %d -> %s\n",
               vertices[sorted_edges[i].u],
               vertices[sorted_edges[i].v],
               sorted_edges[i].weight,
               decision_label(decisions[i]));
    }

    printf("  Selected MST Edges : ");
    for (size_t i = 0; i < mst_count; ++i) {
        printf("%c-%c:%d%s",
               vertices[mst_edges[i].u],
               vertices[mst_edges[i].v],
               mst_edges[i].weight,
               (i + 1 < mst_count) ? ", " : "");
    }
    printf("\n");
    printf("  Total Minimum Cost : %d\n", total_cost);
}

static void print_complexity(void)
{
    printf("Complexity:\n");
    printf("  Time  : O(E log E)  [sorting E edges; DSU find/union is O(E alpha(V))]\n");
    printf("  Space : O(V + E)    [DSU parent/rank arrays of size V and E edge records]\n");
}

int main(void)
{
    const char vertices[] = {'A', 'B', 'C', 'D', 'E'};
    const size_t num_vertices = sizeof(vertices) / sizeof(vertices[0]);

    Edge edges[] = {
        {0, 1, 2}, /* (A, B, 2) */
        {0, 2, 3}, /* (A, C, 3) */
        {1, 2, 1}, /* (B, C, 1) */
        {1, 3, 4}, /* (B, D, 4) */
        {2, 3, 5}, /* (C, D, 5) */
        {2, 4, 6}, /* (C, E, 6) */
        {3, 4, 7}  /* (D, E, 7) */
    };
    const size_t num_edges = sizeof(edges) / sizeof(edges[0]);

    Edge sorted_edges[sizeof(edges) / sizeof(edges[0])];
    for (size_t i = 0; i < num_edges; ++i) {
        sorted_edges[i] = edges[i];
    }

    Edge mst_edges[sizeof(vertices) / sizeof(vertices[0]) - 1];
    EdgeDecision decisions[sizeof(edges) / sizeof(edges[0])];
    int total_cost = 0;

    size_t mst_count = kruskal_mst(num_vertices, sorted_edges, num_edges,
                                   mst_edges, decisions, &total_cost);

    print_separator();
    printf("Question 09: Kruskal's Minimum Cost Spanning Tree (5 Vertices)\n");
    print_separator();
    print_input(vertices, num_vertices, edges, num_edges);
    print_output(vertices, sorted_edges, decisions, num_edges,
                 mst_edges, mst_count, total_cost);
    print_complexity();
    print_separator();

    return 0;
}
