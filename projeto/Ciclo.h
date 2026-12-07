#ifndef CICLO_H
#define CICLO_H
#include "City.h"
#include "Connect.h"

void UpdateBestPath(int **inOut, double *distances, int **inOutA, double *distancesA, int iteration);
int Hamilton(int arestas, Connect *ligs, City *Cities, int Source, int primeSource, double *bestD, int cities, double distance, int **inOut, double *distances, int **inOutA, double *distancesA, int iteration, double **memo6, int mask, int idx, int larg, double *visto);
double GreedyPath(Connect *ligs, int Source, int primeSource, City *Cities, int cities, double distance, int **inOut, double *distances, int iteration, double **memo6);
#endif