#ifndef TASKS_H
#define TASKS_H
#include <stdio.h>
#include "City.h"
#include "Cluster.h"
#include "Connect.h"

void Task1(Cluster clusters, FILE *results);
void Task2(Cluster clusters, FILE *results);
void Task3(FILE *quests, CityMap Cities, Cluster clusters, FILE *results);
void Task4(FILE *quests,  CityMap Cities, Cluster clusters, int *memo4, FILE *results);
int  Task5(CityMap Cities, Cluster clusters, Connect ligs,  FILE *results);
void Task6(int Source, Connect ligs, CityMap Cities, Cluster clusters, int arestas, double **memo6, FILE *results);

#endif