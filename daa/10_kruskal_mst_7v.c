#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

enum { NUM_VERTICES = 7 };

typedef struct {
    int u;
    int v;
    int weight;
} Edge;

typedef struct {
    int parent[NUM_VERTICES];
    int rank[NUM_VERTICES];
} DisjointSet;

static char vertex_label(int v) {
    return (char)('A' + v);
}

static void dsu_init(DisjointSet *dsu, size_t num_vertices) {
    for (size_t i = 0; i < num_vertices; ++i) {
        dsu->parent[i] = (int)i;
        dsu->rank[i] = 0;
    }
}

/* Finds the representative of x using path compression. */
static int dsu_find(DisjointSet *dsu, int x) {
    if (dsu->parent[x] != x) {
        dsu->parent[x] = dsu_find(dsu, dsu->parent[x]);
    }
    return dsu->parent[x];
}

/* Unites the sets containing x and y by rank; returns false if already connected. */
static bool dsu_union(DisjointSet *dsu, int x, int y) {
    int root_x = dsu_find(dsu, x);
    int root_y = dsu_find(dsu, y);

    if (root_x == root_y) {
        return false;
    }

    if (dsu->rank[root_x] < dsu->rank[root_y]) {
        dsu->parent[root_x] = root_y;
    } else if (dsu->rank[root_x] > dsu->rank[root_y]) {
        dsu->parent[root_y] = root_x;
    } else {
        dsu->parent[root_y] = root_x;
        dsu->rank[root_x] += 1;
    }
    return true;
}

static int compare_edges(const void *lhs, const void *rhs) {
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

static void print_vertices(size_t num_vertices) {
    for (size_t i = 0; i < num_vertices; ++i) {
        printf("%c", vertex_label((int)i));
        if (i + 1 < num_vertices) {
            printf(", ");
        }
    }
}

static void print_input_edges(const Edge *edges, size_t num_edges) {
    for (size_t i = 0; i < num_edges; ++i) {
        printf("(%c,%c,%d)", vertex_label(edges[i].u), vertex_label(edges[i].v),
               edges[i].weight);
        if (i + 1 < num_edges) {
            printf(", ");
        }
    }
}

static void print_mst_edges(const Edge *mst, size_t mst_count) {
    for (size_t i = 0; i < mst_count; ++i) {
        printf("%c-%c:%d", vertex_label(mst[i].u), vertex_label(mst[i].v),
               mst[i].weight);
        if (i + 1 < mst_count) {
            printf(", ");
        }
    }
}

static size_t kruskal_mst(Edge *edges, size_t num_edges, size_t num_vertices,
                          Edge *mst, int *total_cost) {
    DisjointSet dsu;
    dsu_init(&dsu, num_vertices);

    qsort(edges, num_edges, sizeof(edges[0]), compare_edges);

    size_t mst_count = 0;
    *total_cost = 0;

    printf("  Edge Decisions (sorted by weight):\n");
    for (size_t i = 0; i < num_edges; ++i) {
        const Edge e = edges[i];
        if (mst_count < num_vertices - 1 && dsu_union(&dsu, e.u, e.v)) {
            mst[mst_count++] = e;
            *total_cost += e.weight;
            printf("    %c-%c (weight %2d) -> ACCEPTED\n",
                   vertex_label(e.u), vertex_label(e.v), e.weight);
        } else {
            printf("    %c-%c (weight %2d) -> REJECTED (%s)\n",
                   vertex_label(e.u), vertex_label(e.v), e.weight,
                   mst_count == num_vertices - 1 ? "MST complete" : "forms cycle");
        }
    }

    return mst_count;
}

int main(void) {
    Edge edges[] = {
        {0, 1, 6},  /* (A, B, 6) */
        {0, 6, 15}, /* (A, G, 15) */
        {1, 2, 11}, /* (B, C, 11) */
        {1, 3, 5},  /* (B, D, 5) */
        {2, 3, 17}, /* (C, D, 17) */
        {2, 5, 9},  /* (C, F, 9) */
        {2, 6, 25}, /* (C, G, 25) */
        {3, 4, 22}, /* (D, E, 22) */
        {4, 5, 10}, /* (E, F, 10) */
        {5, 6, 12}  /* (F, G, 12) */
    };
    const size_t num_edges = sizeof(edges) / sizeof(edges[0]);

    Edge mst[NUM_VERTICES - 1];
    int total_cost = 0;

    printf("======================================================================\n");
    printf("Question 10: Kruskal's Minimum Cost Spanning Tree (7 Vertices)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Vertices (%d) : ", NUM_VERTICES);
    print_vertices(NUM_VERTICES);
    printf("\n");
    printf("  Edges (%zu)   : ", num_edges);
    print_input_edges(edges, num_edges);
    printf("\n");
    printf("Output:\n");

    const size_t mst_count = kruskal_mst(edges, num_edges, NUM_VERTICES, mst, &total_cost);

    printf("  Selected MST Edges : ");
    print_mst_edges(mst, mst_count);
    printf("\n");
    printf("  Total Minimum Cost : %d\n", total_cost);
    printf("Complexity:\n");
    printf("  Time  : O(E log E)\n");
    printf("  Space : O(V + E)\n");
    printf("======================================================================\n");

    return 0;
}
