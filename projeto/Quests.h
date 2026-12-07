#ifndef QUESTS_H
#define QUESTS_H
#include <stdio.h>
#include "City.h"
#include "Cluster.h"
#include "Connect.h"

void QuestsMan(FILE *results, FILE *quests, SortedCity *SortedCities, int cluster_counter, int cities, int *clusters, City *Cities, Connect *ligs, int *memo4, double **memo6);

#endif