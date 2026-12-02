#include <stdio.h>

#define V 5
#define E 12
#define INF 99999

struct Edge {
    int u, v, w;
};

static void print_path(const int parent[], int v) {
    if (parent[v] != -1) {
        print_path(parent, parent[v]);
        printf(" -> ");
    }
    printf("%c", 'A' + v);
}

int main(void) {
    struct Edge edges[E] = {
        {0, 1, 4}, {1, 0, 4},
        {0, 4, 7}, {4, 0, 7},
        {1, 2, 3}, {2, 1, 3},
        {2, 3, 5}, {3, 2, 5},
        {1, 3, 8}, {3, 1, 8},
        {3, 4, 6}, {4, 3, 6}
    };
    int dist[V], parent[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[0] = 0;

    for (int i = 0; i < V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int u = edges[j].u, v = edges[j].v, w = edges[j].w;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
            }
        }
    }

    for (int j = 0; j < E; j++) {
        int u = edges[j].u, v = edges[j].v, w = edges[j].w;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            printf("Negative weight cycle detected\n");
            return 0;
        }
    }

    printf("Shortest paths from A:\n");
    for (int i = 0; i < V; i++) {
        printf("A -> %c : %d (", 'A' + i, dist[i]);
        print_path(parent, i);
        printf(")\n");
    }
    return 0;
}
