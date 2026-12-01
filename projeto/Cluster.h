#ifndef CLUSTER_H
#define CLUSTER_H
#include <stdio.h>

typedef struct {
    int city_number;
    int cluster_root;
} SortedCity;

void WCQU(int operations, FILE *map, int *clusters, int cities);
int cmpSorted(const void *x, const void *y);
void SortedCityMan(SortedCity *SortedCities, int cities, int *clusters);
int  ClusterMan(int cities, SortedCity *SortedCities, int operations);

#endif