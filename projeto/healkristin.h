#ifndef HEALKRISTIN_H
#define HEALKRISTIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#include <float.h>

typedef struct {
    int x;
    int y;
    int city_number;
    int cluster_root;
} City;

typedef struct {
    int city_number;
    int cluster_root;
} SortedCity;

typedef struct{
    double distance;
    int City_in;
    int City_out;
    int seen;
} Connect;

void FileMan(int argc, char **argv, FILE **map, FILE **quests, FILE **position, char *filenameResult);
void SortedCityMan(SortedCity *SortedCities, int cities, int* clusters);
int cmpSorted(const void *x, const void *y);
void CityMan(FILE* map, City *Cities, int cities, int X_max, int Y_max, int* clusters);
int ClusterMan(int cities, SortedCity *SortedCities, int operations);
void QuestsMan(FILE* results, FILE* quests, SortedCity *SortedCities, int cluster_counter, int cities, int* clusters, City *Cities, Connect *ligs);
void WCQU(int operations, FILE* map, int* clusters, int cities);
long long dist2(City *a, City *b, int *cluster);
double dist(City *a, City *b);
int cmpConnect(const void *x, const void *y);
void ResetLigs(Connect *ligs);
int Hamilton(int arestas, Connect *ligs, City *Cities, int Source, int primeSource, double *bestD, int cities, double distance, int **inOut, double* distances, int **inOutA, double* distancesA, int iteration);
void UpdateBestPath(int **inOut, double *distances, int **inOutA, double *distancesA, int iteration);
double GreedyPath(Connect *ligs, int Source, int primeSource, City *Cities, int cities, double distance, int **inOut, double* distances, int iteration);
void prim(City *Cities, int cities, int *cluster, int p[], long long w[]);
void Task1(int cluster_counter, FILE* results);
void Task2(SortedCity *SortedCities, int cluster_counter, int cities, FILE* results);
void Task3(FILE* quests, City *Cities, int cities, int *clusters, FILE* results, int cluster_counter);
void Task4(FILE* quests, City *Cities, int cities, int *clusters, FILE* results, int cluster_counter);
int Task5(City *Cities, int cities, int *cluster, int cluster_counter, FILE *results, Connect *ligs);
void Task6(FILE *results, int Source, Connect *ligs, City *Cities, int cities, int arestas);
#endif