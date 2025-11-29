#ifndef MAP_H
#define MAP_H

#define MAX_NODES 8

void initMap();
void loadLocations();
int nodeId(char *name);
char *nodeName(int id);
int shortestPath(int src, int dest, int path[], int *len);
void printNodes();
int distance(const char *a, const char *b);
void printCityLayout();

#endif
