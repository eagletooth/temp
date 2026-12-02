#include <stdio.h>

#define V 4

int graph[4][4] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
};
int path[V];
char names[V] = {'A', 'B', 'C', 'D'};

int isSafe(int v, int pos) {
    if (!graph[path[pos - 1]][v])
        return 0;
    for (int i = 0; i < pos; i++) {
        if (path[i] == v)
            return 0;
    }
    return 1;
}

void hamCycle(int pos) {
    if (pos == V) {
        if (graph[path[pos - 1]][path[0]]) {
            for (int i = 0; i < V; i++)
                printf("%c -> ", names[path[i]]);
            printf("%c\n", names[path[0]]);
        }
        return;
    }
    for (int v = 1; v < V; v++) {
        if (isSafe(v, pos)) {
            path[pos] = v;
            hamCycle(pos + 1);
        }
    }
}

int main(void) {
    path[0] = 0;
    printf("Hamiltonian cycles from A:\n");
    hamCycle(1);
    printf("Time Complexity: O(V!) | Space Complexity: O(V)\n");
    return 0;
}
