#include <stdio.h>

struct Edge {
    int u, v, w;
};

int parent[7];

int find(int i) {
    while (parent[i] != i)
        i = parent[i];
    return i;
}

void union_set(int a, int b) {
    parent[find(a)] = find(b);
}

int main(void) {
    int n = 7, e = 10;
    struct Edge edges[] = {
        {0, 1, 6}, {0, 6, 15}, {1, 2, 11}, {1, 3, 5}, {2, 3, 17},
        {2, 5, 9}, {2, 6, 25}, {3, 4, 22}, {4, 5, 10}, {5, 6, 12}
    };

    for (int i = 0; i < e - 1; i++) {
        for (int j = 0; j < e - i - 1; j++) {
            if (edges[j].w > edges[j + 1].w) {
                struct Edge tmp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = tmp;
            }
        }
    }

    for (int i = 0; i < n; i++)
        parent[i] = i;

    int cost = 0, count = 0;
    printf("MST edges:\n");
    for (int i = 0; i < e && count < n - 1; i++) {
        int u = edges[i].u, v = edges[i].v, w = edges[i].w;
        if (find(u) != find(v)) {
            union_set(u, v);
            printf("%c - %c : %d\n", 'A' + u, 'A' + v, w);
            cost += w;
            count++;
        }
    }

    printf("Total MST cost: %d\n", cost);
    printf("Time Complexity: O(E log E) | Space Complexity: O(V + E)\n");
    return 0;
}
