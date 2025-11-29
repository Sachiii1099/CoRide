#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "map.h"

int graph[MAX_NODES][MAX_NODES];
char nodeNames[MAX_NODES][20];

void initMap() {
    strcpy(nodeNames[0], "A");
    strcpy(nodeNames[1], "B");
    strcpy(nodeNames[2], "C");
    strcpy(nodeNames[3], "D");
    strcpy(nodeNames[4], "E");
    strcpy(nodeNames[5], "F");
    strcpy(nodeNames[6], "G");
    strcpy(nodeNames[7], "H");

    int i, j;
    for (i = 0; i < MAX_NODES; i++)
        for (j = 0; j < MAX_NODES; j++)
            graph[i][j] = (i == j ? 0 : INT_MAX);

    // Main route: A-B-C-D-E-F-G-H
    graph[0][1] = 4; graph[1][0] = 4;
    graph[1][2] = 6; graph[2][1] = 6;
    graph[2][3] = 5; graph[3][2] = 5;
    graph[3][4] = 3; graph[4][3] = 3;
    graph[4][5] = 2; graph[5][4] = 2;
    graph[5][6] = 7; graph[6][5] = 7;
    graph[6][7] = 4; graph[7][6] = 4;
    // Add more interconnections for complexity
    graph[0][2] = 10; graph[2][0] = 10; // A-C
    graph[1][4] = 8; graph[4][1] = 8;  // B-E
    graph[2][5] = 12; graph[5][2] = 12; // C-F
    graph[3][6] = 15; graph[6][3] = 15; // D-G
    graph[4][7] = 9; graph[7][4] = 9;  // E-H
    graph[1][5] = 14; graph[5][1] = 14; // B-F
    graph[0][7] = 20; graph[7][0] = 20; // A-H
}

void loadLocations() {
    initMap();
}

int nodeId(char *name) {
    int i;
    for (i = 0; i < MAX_NODES; i++)
        if (strcmp(nodeNames[i], name) == 0) return i;
    return -1;
}

char* nodeName(int id) {
    if (id < 0 || id >= MAX_NODES) return "";
    return nodeNames[id];
}

int shortestPath(int src, int dest, int path[], int *len) {
    int dist[MAX_NODES], visited[MAX_NODES], parent[MAX_NODES];
    int i, j;

    for (i = 0; i < MAX_NODES; i++) {
        dist[i] = INT_MAX;
        visited[i] = 0;
        parent[i] = -1;
    }

    dist[src] = 0;

    for (i = 0; i < MAX_NODES - 1; i++) {
        int min = INT_MAX, u = -1;
        for (j = 0; j < MAX_NODES; j++)
            if (!visited[j] && dist[j] < min) {
                min = dist[j];
                u = j;
            }

        if (u == -1) break;
        visited[u] = 1;

        for (j = 0; j < MAX_NODES; j++) {
            if (graph[u][j] != INT_MAX && dist[u] + graph[u][j] < dist[j]) {
                dist[j] = dist[u] + graph[u][j];
                parent[j] = u;
            }
        }
    }

    int idx = 0;
    int cur = dest;
    while (cur != -1) {
        path[idx++] = cur;
        cur = parent[cur];
    }

    int k;
    for (i = 0, j = idx - 1; i < j; i++, j--) {
        k = path[i];
        path[i] = path[j];
        path[j] = k;
    }

    *len = idx;
    if (dist[dest] == INT_MAX) return -1;
    return dist[dest];
}

void printNodes() {
    int i;
    for (i = 0; i < MAX_NODES; i++)
        printf("%d. %s\n", i, nodeNames[i]);
}

int distance(const char *a, const char *b) {
    if (!a || !b) return 99999;
    char ta[20], tb[20];
    strncpy(ta, a, 19); ta[19] = 0;
    strncpy(tb, b, 19); tb[19] = 0;
    int ida = nodeId(ta);
    int idb = nodeId(tb);
    if (ida == -1 || idb == -1) return 99999;
    int path[32], len;
    int d = shortestPath(ida, idb, path, &len);
    if (d < 0) return 99999;
    return d;
}

void printCityLayout() {
    printf("\nCity Layout (Map):\n");
    printf("      B---C---D\n");
    printf("     /|  |  |  \\\n");
    printf("A--+ |  |  |   +--E\n");
    printf("|  |  |  |   /   |\n");
    printf("|  +--F---+--G---+\n");
    printf("|              |  \n");
    printf("+--------------H--+\n");
}
