#include <stdio.h>

#define V 5
#define INF 99999

static void print_path(const int parent[], int v) {
    if (parent[v] != -1) {
        print_path(parent, parent[v]);
        printf(" -> ");
    }
    printf("%c", 'A' + v);
}

static void dijkstra(const int graph[V][V], int src) {
    int dist[V], visited[V], parent[V];
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = -1;
        for (int i = 0; i < V; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        }
        if (u == -1 || dist[u] == INF) break;
        visited[u] = 1;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] != INF &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("Shortest paths from %c:\n", 'A' + src);
    for (int i = 0; i < V; i++) {
        printf("%c -> %c : %d (", 'A' + src, 'A' + i, dist[i]);
        print_path(parent, i);
        printf(")\n");
    }
}

int main(void) {
    int graph[V][V] = {
        {0,   4,   INF, INF, 7},
        {4,   0,   3,   8,   INF},
        {INF, 3,   0,   5,   INF},
        {INF, 8,   5,   0,   6},
        {7,   INF, INF, 6,   0}
    };
    dijkstra(graph, 0);
    return 0;
}
