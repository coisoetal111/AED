#ifndef CLUSTER_H
#define CLUSTER_H

#include <stdio.h>

/* Ponteiro opaco para o módulo de clusters */
typedef struct ClusterSet *Cluster;

/* Construtor e Destruidor */
Cluster Create_Clusters(int cities);
void Destroy_Clusters(Cluster cl);

/* Processamento do ficheiro .map (Union-Find + ordenação para Task 2) */
void Cluster_Build(Cluster cl, FILE *map, int operations);

/* Getters */
int Cluster_Total(Cluster cl);
int Cluster_GetRoot(Cluster cl, int idx);
int Cluster_GetSortedCityNumber(Cluster cl, int idx);
int Cluster_GetSortedClusterRoot(Cluster cl, int idx);
int Cluster_TotalCities(Cluster cl);

#endif