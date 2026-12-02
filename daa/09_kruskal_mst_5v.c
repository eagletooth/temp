#include <stdio.h>

#define V 5
#define E 7

struct Edge {
    int u, v, w;
};

int parent[V];

int find(int i)
{
    while (parent[i] != i) {
        i = parent[i];
    }
    return i;
}

void unite(int a, int b)
{
    parent[find(a)] = find(b);
}

int main(void)
{
    struct Edge edges[E] = {
        {0, 1, 2}, {0, 2, 3}, {1, 2, 1}, {1, 3, 4},
        {2, 3, 5}, {2, 4, 6}, {3, 4, 7}
    };

    for (int i = 0; i < E - 1; i++) {
        for (int j = 0; j < E - 1 - i; j++) {
            if (edges[j].w > edges[j + 1].w) {
                struct Edge tmp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = tmp;
            }
        }
    }

    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }

    int cost = 0, count = 0;
    printf("MST edges:\n");
    for (int i = 0; i < E && count < V - 1; i++) {
        int u = find(edges[i].u);
        int v = find(edges[i].v);
        if (u != v) {
            unite(u, v);
            printf("%c - %c : %d\n", 'A' + edges[i].u, 'A' + edges[i].v, edges[i].w);
            cost += edges[i].w;
            count++;
        }
    }

    printf("Total MST cost: %d\n", cost);
    printf("Time Complexity: O(E log E) | Space Complexity: O(V + E)\n");
    return 0;
}
