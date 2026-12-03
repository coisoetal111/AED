#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "Files.h"
#include "City.h"
#include "Cluster.h"
#include "Connect.h"
#include "Quests.h"


int main(int argc, char **argv){

    FILE *map = NULL;
    FILE *quests = NULL;
    FILE *position = NULL;
    FILE *results = NULL;
    char filenameResult[1024];
    int cities = 0;

    /*
     *  Primeiro passo: 
     */
    
    FileMan(argc, argv, &map, &quests, &position, filenameResult);
    if(map == NULL || position == NULL || quests == NULL) exit(0); 
    
    /*
     *  Segundo passo: 
     */
    //contagem do número de cidades
    int operations;
    if(fscanf(map, "%d %d", &cities, &operations) != 2) exit(0);
    if(cities <= 0 || operations < 0 || cities > INT_MAX || operations > INT_MAX) exit(0);

    //agrupamento em clusters
    int *clusters = malloc(cities * sizeof(int));
    if (clusters == NULL) exit(0);
    WCQU(operations, map, clusters, cities);

    SortedCity *SortedCities = malloc(cities * sizeof(SortedCity));
    if(SortedCities == NULL) exit(0);

    SortedCityMan(SortedCities, cities, clusters);

    //guardar informações do position
    int X_max, Y_max;
    if(fscanf(position, "%d %d", &X_max, &Y_max) != 2) exit(0);
    if(X_max <= 0 || Y_max <= 0) exit(0);

    City *Cities = malloc(cities * sizeof(City));
    if(Cities == NULL) exit(0);

    CityMan(position, Cities, cities , X_max, Y_max, clusters);

    int cluster_counter = ClusterMan(cities, SortedCities, operations);


    int *memo4 = calloc(cities, sizeof(int));
    if(memo4 == NULL) exit(0);

    double **memo6 = calloc(cities, sizeof(double));
    if(memo6 == NULL) exit(0);
    for (int i = 0; i < cities; i++) {
        memo6[i] = calloc(cities, sizeof(double));
        if(memo6[i] == NULL) exit(0);
    }

    Connect *ligs = malloc(cities * sizeof(Connect));
    if (ligs == NULL) exit(0);

    results = fopen(filenameResult, "w");
    if(results == NULL) exit(0);
    QuestsMan(results, quests, SortedCities, cluster_counter, cities, clusters, Cities, ligs, memo4, memo6);

    fclose(map);
    fclose(quests);
    fclose(position);
    fclose(results);
    free(clusters);
    free(Cities);
    free(SortedCities);
    free(ligs);
    free(memo4);
    for (int i = 0; i < cities; i++) {
        free(memo6[i]);
    }
    free(memo6);
    
    return 0;
 
}

