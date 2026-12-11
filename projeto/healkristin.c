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
     * Primeiro passo: 
     *  Checkar se os argumentos inseridos são validos (.quests, .map, .position (nesta ordem)) e abrir-los
     *  e criar o ficheiro .results 
     */
    
    FileMan(argc, argv, &map, &quests, &position, filenameResult);
    if(map == NULL || position == NULL || quests == NULL) exit(0); 
    
    /*
     * Segundo passo:
     *  Tratamento de dados dos ficheiros map e position e inicialização das structs inserindo os valores pertendidos
     *  em clusters e Cities. Criação de um array de memoria memo4 para a task4.  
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


    Connect ligs = Create_Connections(cities);

    /*
     * Terceiro passo:
     *  Abertura do ficheiro de resultados (.results) e
     *  iniciar a leitura do .quests para desempenhar as tasks pertendidas
     */
    results = fopen(filenameResult, "w");
    if(results == NULL) exit(0);
    QuestsMan(results, quests, clusters, Cities, ligs, memo4);

    /*
     * Ultimo passo: 
     *  Limpeza, destruição e fechamento das structs, arrays e ficheiros 
     */
    fclose(map);
    fclose(quests);
    fclose(position);
    fclose(results);
    Destroy_Clusters(clusters);
    Destroy_Cities(Cities);
    Destroy_Connections(ligs);
    free(memo4);
    
    return 0;
 
}

