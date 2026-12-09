#ifndef CICLO_H
#define CICLO_H
#include "City.h"
#include "Connect.h"

void UpdateBestPath(int **inOut, double *distances, int **inOutA, double *distancesA, int iteration);
int Hamilton(int arestas, Connect ligs, CityMap Cities, int Source, int primeSource, double *bestD, double distance, int **inOut, double* distances, int **inOutA, double* distancesA, int iteration, int mask, int idx, int larg, double *nononoyoualreadyexist);
double GreedyPath(Connect ligs, int Source, int primeSource, CityMap Cities, double distance, int **inOut, double *distances, int iteration);
#endif