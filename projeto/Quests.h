#ifndef QUESTS_H
#define QUESTS_H
#include <stdio.h>
#include "City.h"
#include "Cluster.h"
#include "Connect.h"

void QuestsMan(FILE *results, FILE *quests, Cluster clusters, CityMap Cities, Connect ligs, int *memo4, double **memo6);

#endif