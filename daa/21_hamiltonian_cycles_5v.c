#include <stdio.h>

#define V 5

static int graph[V][V] = {
    {0, 1, 1, 0, 1},
    {1, 0, 1, 0, 0},
    {1, 1, 0, 1, 0},
    {0, 0, 1, 0, 1},
    {1, 0, 0, 1, 0}
};
static int path[V], visited[V];

static void hamCycle(int pos) {
    if (pos == V) {
        if (graph[path[V - 1]][path[0]]) {
            for (int i = 0; i < V; i++) {
                printf("%c -> ", 'A' + path[i]);
            }
            printf("%c\n", 'A' + path[0]);
        }
        return;
    }

    for (int v = 1; v < V; v++) {
        if (!visited[v] && graph[path[pos - 1]][v]) {
            visited[v] = 1;
            path[pos] = v;
            hamCycle(pos + 1);
            visited[v] = 0;
        }
    }
}

int main(void) {
    path[0] = 0;
    visited[0] = 1;
    printf("Hamiltonian cycles from A:\n");
    hamCycle(1);
    printf("Time Complexity: O(V!) | Space Complexity: O(V)\n");
    return 0;
}
