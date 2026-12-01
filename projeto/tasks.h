#ifndef TASKS_H
#define TASKS_H
#include <stdio.h>
#include "city.h"
#include "cluster.h"
#include "connect.h"

void Task1(int cluster_counter, FILE *results);
void Task2(SortedCity *SortedCities, int cluster_counter, int cities, FILE *results);
void Task3(FILE *quests, City *Cities, int cities, int *clusters, FILE *results, int cluster_counter);
void Task4(FILE *quests, City *Cities, int cities, int *clusters, FILE *results, int cluster_counter, int *memo4);
int  Task5(City *Cities, int cities, int *cluster, int cluster_counter, FILE *results, Connect *ligs);
void Task6(FILE *results, int Source, Connect *ligs, City *Cities, int cities, int arestas);

#endif