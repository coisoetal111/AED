#ifndef PRIM_H
#define PRIM_H
#include "City.h"

long long dist2(City *a, City *b, int *cluster);
void prim(City *Cities, int cities, int *cluster, int p[], long long w[]);

#endif