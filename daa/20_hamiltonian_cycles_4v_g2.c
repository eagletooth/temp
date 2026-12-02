#include <stdio.h>

#define V 4

int graph[V][V] = {
    {0, 1, 1, 1}, /* A: B, C, D */
    {1, 0, 0, 1}, /* B: A, D */
    {1, 0, 0, 1}, /* C: A, D */
    {1, 1, 1, 0}  /* D: A, B, C */
};

int path[V];

int isSafe(int v, int pos) {
    if (!graph[path[pos - 1]][v])
        return 0;
    for (int i = 0; i < pos; i++)
        if (path[i] == v)
            return 0;
    return 1;
}

void hamCycle(int pos) {
    if (pos == V) {
        if (graph[path[pos - 1]][path[0]]) {
            for (int i = 0; i < V; i++)
                printf("%c -> ", 'A' + path[i]);
            printf("%c\n", 'A' + path[0]);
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
