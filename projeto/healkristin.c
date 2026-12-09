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
    Cluster clusters = Create_Clusters(cities);
    Cluster_Build(clusters, map, operations);

    //guardar informações do position
    int X_max, Y_max;
    if(fscanf(position, "%d %d", &X_max, &Y_max) != 2) exit(0);
    if(X_max <= 0 || Y_max <= 0) exit(0);

    CityMap Cities = Create_Cities(cities);

    City_Read_FILE(position, Cities, X_max, Y_max, clusters);

    int *memo4 = calloc(cities, sizeof(int));
    if(memo4 == NULL) exit(0);

    double **memo6 = calloc(cities, sizeof(double));
    if(memo6 == NULL) exit(0);
    for (int i = 0; i < cities; i++) {
        memo6[i] = calloc(cities, sizeof(double));
        if(memo6[i] == NULL) exit(0);
    }

    Connect ligs = Create_Connections(cities);

    results = fopen(filenameResult, "w");
    if(results == NULL) exit(0);
    QuestsMan(results, quests, clusters, Cities, ligs, memo4, memo6);

    fclose(map);
    fclose(quests);
    fclose(position);
    fclose(results);
    Destroy_Clusters(clusters);
    Destroy_Cities(Cities);
    Destroy_Connections(ligs);
    free(memo4);
    for (int i = 0; i < cities; i++) {
        free(memo6[i]);
    }
    free(memo6);
    
    return 0;
 
}

