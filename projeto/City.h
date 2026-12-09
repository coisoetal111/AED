#ifndef CITY_H
#define CITY_H

#include "Cluster.h"
#include <stdio.h>

/* Ponteiro opaco para o conjunto de cidades */
typedef struct Cities *CityMap;

/* Construtor e Destruidor */
CityMap Create_Cities(int num_cities);
void    Destroy_Cities(CityMap c);

/* Getters */
int City_Getx(CityMap c, int idx);
int City_Gety(CityMap c, int idx);
int City_GetNumber(CityMap c, int idx);
int City_GetCluster_root(CityMap c, int idx);
int City_Total(CityMap c);

/* Inicialização em lote (.position) e operações */
void   City_Read_FILE(FILE *position, CityMap c, int X_max, int Y_max, Cluster cl);

#endif