#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t u;
    size_t v;
    int weight;
} EdgeInput;

typedef struct AdjNode {
    size_t to;
    int weight;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    size_t num_vertices;
    AdjNode **adj;
} Graph;

typedef struct {
    size_t vertex;
    int dist;
} HeapItem;

typedef struct {
    HeapItem *data;
    size_t *pos;
    size_t size;
    size_t capacity;
} MinHeap;

static Graph *graph_create(size_t num_vertices) {
    Graph *g = malloc(sizeof(*g));
    if (g == NULL) {
        return NULL;
    }
    g->num_vertices = num_vertices;
    g->adj = calloc(num_vertices, sizeof(*g->adj));
    if (g->adj == NULL) {
        free(g);
        return NULL;
    }
    return g;
}

static void graph_destroy(Graph *g) {
    if (g == NULL) {
        return;
    }
    for (size_t i = 0; i < g->num_vertices; ++i) {
        AdjNode *cur = g->adj[i];
        while (cur != NULL) {
            AdjNode *next = cur->next;
            free(cur);
            cur = next;
        }
    }
    free(g->adj);
    free(g);
}

static bool graph_add_directed_edge(Graph *g, size_t u, size_t v, int weight) {
    AdjNode *node = malloc(sizeof(*node));
    if (node == NULL) {
        return false;
    }
    node->to = v;
    node->weight = weight;
    node->next = g->adj[u];
    g->adj[u] = node;
    return true;
}

static bool graph_add_undirected_edge(Graph *g, size_t u, size_t v, int weight) {
    if (!graph_add_directed_edge(g, u, v, weight)) {
        return false;
    }
    if (u != v && !graph_add_directed_edge(g, v, u, weight)) {
        return false;
    }
    return true;
}

static MinHeap *heap_create(size_t capacity) {
    MinHeap *h = malloc(sizeof(*h));
    if (h == NULL) {
        return NULL;
    }
    h->data = malloc(capacity * sizeof(*h->data));
    h->pos = malloc(capacity * sizeof(*h->pos));
    if (h->data == NULL || h->pos == NULL) {
        free(h->data);
        free(h->pos);
        free(h);
        return NULL;
    }
    for (size_t i = 0; i < capacity; ++i) {
        h->pos[i] = SIZE_MAX;
    }
    h->size = 0;
    h->capacity = capacity;
    return h;
}

static void heap_destroy(MinHeap *h) {
    if (h == NULL) {
        return;
    }
    free(h->data);
    free(h->pos);
    free(h);
}

static void heap_swap(MinHeap *h, size_t i, size_t j) {
    HeapItem tmp = h->data[i];
    h->data[i] = h->data[j];
    h->data[j] = tmp;
    h->pos[h->data[i].vertex] = i;
    h->pos[h->data[j].vertex] = j;
}

static bool heap_less(HeapItem a, HeapItem b) {
    if (a.dist != b.dist) {
        return a.dist < b.dist;
    }
    return a.vertex < b.vertex;
}

static void heap_sift_up(MinHeap *h, size_t idx) {
    while (idx > 0) {
        size_t parent = (idx - 1) / 2;
        if (heap_less(h->data[idx], h->data[parent])) {
            heap_swap(h, idx, parent);
            idx = parent;
        } else {
            break;
        }
    }
}

static void heap_sift_down(MinHeap *h, size_t idx) {
    while (true) {
        size_t left = 2 * idx + 1;
        size_t right = 2 * idx + 2;
        size_t smallest = idx;

        if (left < h->size && heap_less(h->data[left], h->data[smallest])) {
            smallest = left;
        }
        if (right < h->size && heap_less(h->data[right], h->data[smallest])) {
            smallest = right;
        }
        if (smallest != idx) {
            heap_swap(h, idx, smallest);
            idx = smallest;
        } else {
            break;
        }
    }
}

static void heap_push_or_decrease(MinHeap *h, size_t vertex, int dist) {
    size_t idx = h->pos[vertex];
    if (idx == SIZE_MAX) {
        idx = h->size++;
        h->data[idx].vertex = vertex;
        h->data[idx].dist = dist;
        h->pos[vertex] = idx;
        heap_sift_up(h, idx);
    } else if (dist < h->data[idx].dist) {
        h->data[idx].dist = dist;
        heap_sift_up(h, idx);
    }
}

static HeapItem heap_pop(MinHeap *h) {
    HeapItem top = h->data[0];
    h->pos[top.vertex] = SIZE_MAX;
    --h->size;
    if (h->size > 0) {
        h->data[0] = h->data[h->size];
        h->pos[h->data[0].vertex] = 0;
        heap_sift_down(h, 0);
    }
    return top;
}

static bool dijkstra(const Graph *g, size_t source, int *dist, int *parent) {
    const size_t n = g->num_vertices;
    bool *visited = calloc(n, sizeof(*visited));
    MinHeap *heap = heap_create(n);
    if (visited == NULL || heap == NULL) {
        free(visited);
        heap_destroy(heap);
        return false;
    }

    for (size_t i = 0; i < n; ++i) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }

    dist[source] = 0;
    heap_push_or_decrease(heap, source, 0);

    while (heap->size > 0) {
        HeapItem cur = heap_pop(heap);
        size_t u = cur.vertex;
        if (visited[u]) {
            continue;
        }
        visited[u] = true;

        for (const AdjNode *edge = g->adj[u]; edge != NULL; edge = edge->next) {
            size_t v = edge->to;
            if (!visited[v] && dist[u] != INT_MAX && edge->weight <= INT_MAX - dist[u]) {
                int candidate = dist[u] + edge->weight;
                if (candidate < dist[v]) {
                    dist[v] = candidate;
                    parent[v] = (int)u;
                    heap_push_or_decrease(heap, v, candidate);
                }
            }
        }
    }

    free(visited);
    heap_destroy(heap);
    return true;
}

static void print_path(const char *labels, const int *parent, size_t target, size_t n) {
    size_t *stack = malloc(n * sizeof(*stack));
    if (stack == NULL) {
        printf("(memory error)");
        return;
    }
    size_t len = 0;
    int cur = (int)target;
    while (cur != -1 && len < n) {
        stack[len++] = (size_t)cur;
        cur = parent[cur];
    }
    for (size_t i = len; i > 0; --i) {
        printf("%c", labels[stack[i - 1]]);
        if (i > 1) {
            printf(" -> ");
        }
    }
    free(stack);
}

int main(void) {
    const char labels[] = {'A', 'B', 'C', 'D', 'E'};
    const size_t num_vertices = sizeof(labels) / sizeof(labels[0]);
    const size_t source = 0; /* A */

    const EdgeInput edges[] = {
        {0, 1, 4}, /* (A, B, 4) */
        {0, 4, 7}, /* (A, E, 7) */
        {1, 2, 3}, /* (B, C, 3) */
        {1, 3, 8}, /* (B, D, 8) */
        {2, 3, 5}, /* (C, D, 5) */
        {3, 4, 6}  /* (D, E, 6) */
    };
    const size_t num_edges = sizeof(edges) / sizeof(edges[0]);

    Graph *g = graph_create(num_vertices);
    if (g == NULL) {
        fprintf(stderr, "Failed to allocate graph.\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < num_edges; ++i) {
        if (!graph_add_undirected_edge(g, edges[i].u, edges[i].v, edges[i].weight)) {
            fprintf(stderr, "Failed to add edge.\n");
            graph_destroy(g);
            return EXIT_FAILURE;
        }
    }

    int dist[5];
    int parent[5];
    if (!dijkstra(g, source, dist, parent)) {
        fprintf(stderr, "Failed to run Dijkstra's algorithm.\n");
        graph_destroy(g);
        return EXIT_FAILURE;
    }

    printf("======================================================================\n");
    printf("Question 15: Route Optimization (Dijkstra's Algorithm)\n");
    printf("======================================================================\n");
    printf("Input:\n");
    printf("  Vertices      : ");
    for (size_t i = 0; i < num_vertices; ++i) {
        printf("%c%s", labels[i], (i + 1 < num_vertices) ? ", " : "\n");
    }
    printf("  Source        : %c\n", labels[source]);
    printf("  Edges (U,V,W) : ");
    for (size_t i = 0; i < num_edges; ++i) {
        printf("(%c,%c,%d)%s",
               labels[edges[i].u],
               labels[edges[i].v],
               edges[i].weight,
               (i + 1 < num_edges) ? ", " : " [Undirected]\n");
    }

    printf("Output:\n");
    printf("  Shortest Distances & Paths from Source %c:\n", labels[source]);
    for (size_t i = 0; i < num_vertices; ++i) {
        printf("    %c -> %c : Distance = ", labels[source], labels[i]);
        if (dist[i] == INT_MAX) {
            printf("INF | Path: Unreachable\n");
        } else {
            printf("%2d | Path: ", dist[i]);
            print_path(labels, parent, i, num_vertices);
            printf("\n");
        }
    }
    printf("  Summary : ");
    for (size_t i = 0; i < num_vertices; ++i) {
        if (dist[i] == INT_MAX) {
            printf("%c:INF", labels[i]);
        } else {
            printf("%c:%d", labels[i], dist[i]);
        }
        printf("%s", (i + 1 < num_vertices) ? ", " : "\n");
    }

    printf("Complexity:\n");
    printf("  Time  : O((V + E) log V)\n");
    printf("  Space : O(V + E)\n");
    printf("======================================================================\n");

    graph_destroy(g);
    return EXIT_SUCCESS;
}
