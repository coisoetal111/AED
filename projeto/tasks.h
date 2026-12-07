#ifndef TASKS_H
#define TASKS_H
#include <stdio.h>
#include "City.h"
#include "Cluster.h"
#include "Connect.h"

void Task1(int cluster_counter, FILE *results);
void Task2(SortedCity *SortedCities, int cluster_counter, int cities, FILE *results);
void Task3(FILE *quests, City *Cities, int cities, int *clusters, FILE *results, int cluster_counter);
void Task4(FILE *quests, City *Cities, int cities, int *clusters, FILE *results, int cluster_counter, int *memo4);
int  Task5(City *Cities, int cities, int *cluster, int cluster_counter, FILE *results, Connect *ligs);
void Task6(FILE *results, int Source, Connect *ligs, City *Cities, int cities, int arestas, double **memo6);

#endif