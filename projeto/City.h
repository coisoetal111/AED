#ifndef CITY_H
#define CITY_H
#include <stdio.h>

typedef struct {
    int x;
    int y;
    int city_number;
    int cluster_root;
} City;

void   CityMan(FILE *position, City *Cities, int cities, int X_max, int Y_max, int *clusters);
double dist(const City *a, const City *b);

#endif