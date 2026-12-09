/******************************************************************************
 *
 * NOME:
 *   tasks.c
 *
 * DESCRIÇÃO:
 *   Implementação do codigo principal para o projeto.
 *   Inclui as 6 tasks pedidas para o projeto cumprindo
 *   os requesitos dados pelo guião do projeto.
 *
 ******************************************************************************/
#include <stdlib.h>
#include <math.h> 
#include <float.h>
#include "tasks.h" 
#include "mst.h"
#include "Ciclo.h"

/*
 *  Função:
 *    Task1
 *
 *  Descrição:
 *    Imprime o número de clusters existentes
 *    no ficheiro .results.
 *
 *  Argumentos:
 *    Inteiro com o numero de clusters existentes:
 *    int cluster_counter
 *
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 *
 *  Valor que retorna:
 *    Nada.
 */
void Task1(Cluster clusters, FILE *results){

    fprintf(results, "Task1 %d\n\n", Cluster_Total(clusters));
    return; 
}


/*
 *  Função:
 *    Task2
 *
 *  Descrição:
 *    Imprime as cidades pertencentes a cada cluster
 *    no ficheiro .results.
 *  Argumentos:
 *    Struct SortedCity que guarda as cidades ordenadas por cluster:
 *    SortedCity *SortedCities
 *
 *    Inteiro com o numero de clusters existentes:
 *    int cluster_counter
 *
 *    Inteiro com o numero de cidades:
 *    int cities
 *
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 *
 *  Valor que retorna:
 *    Nada.
 */

void Task2(Cluster clusters, FILE *results){
    int cluster_counter = Cluster_Total(clusters);
    int cities = Cluster_TotalCities(clusters);

    fprintf(results, "Task2 %d", cluster_counter);
    if(cluster_counter == cities){ 
        for(int i = 1; i <= cities; i++) fprintf(results, "\nCluster: %d", i);
        fprintf(results, "\n\n");
        return;
    }
    int j = 0;
    for(int i = 0; i < cities; i++){
        int root = Cluster_GetSortedClusterRoot(clusters, i);
        if(root != j){
            j = root;
            fprintf(results, "\nCluster:");
        }
        fprintf(results, " %d", Cluster_GetSortedCityNumber(clusters, i));
    }
    fprintf(results, "\n\n");

    return;
}

/*
 *  Função:
 *    Task3
 *
 *  Descrição:
 *    Calcula e imprime a cidade mais próxima
 *    de uma cidade referência
 *    no ficheiro .results.
 *  Argumentos:
 *    Tipo File que guarda o ficheiro .quests:
 *    FILE* quests
 * 
 *    CityMap que guarda as cidades:
 *    CityMap Cities
 *
 *    Inteiro com o numero de cidades:
 *    int cities
 *    
 *    Array de inteiros de raizes das respetivas cidades
 *    int *clusters
 *
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 * 
 *    Inteiro com o numero de clusters existentes:
 *    int cluster_counter
 *
 *  Valor que retorna:
 *    Nada.
 */
void Task3(FILE *quests, CityMap Cities, Cluster clusters, FILE *results){
    int city_ref, cluster_ref;
    long long best_distance = -1; //nao existe ainda nao foi encontrado
    int closest_city = -2; //mesmo motivo que acima mas caso tudo pertença ao mesmo cluster ja temos que é -2 como pedido
    int cities = City_Total(Cities);
    int cluster_counter = Cluster_Total(clusters);

    if(fscanf(quests, " %d", &city_ref) != 1) exit(0);

    /*
    *  Confirma se é um caso particular no qual
    *  o output pertendido é -2.
    */
    if(cluster_counter == 1 || city_ref < 1 || city_ref > cities){
    fprintf(results, "Task3 %d -2\n\n", city_ref); 
    return;
    }

    cluster_ref = Cluster_GetRoot(clusters, city_ref - 1);
    int ref_x = City_Getx(Cities, city_ref - 1);
    int ref_y = City_Gety(Cities, city_ref - 1);

    for(int i = 0; i < cities;i++){
        if(Cluster_GetRoot(clusters, i) == cluster_ref) continue;
        long long dy = (long long) ref_y - City_Gety(Cities, i); 
        long long dx = (long long) ref_x - City_Getx(Cities, i);
            long long distance = (dy*dy)+(dx*dx);
            if(best_distance == -1 || distance < best_distance){ //primeira vez ou comparando
            best_distance = distance;
            closest_city = City_GetNumber(Cities, i);
            }
        }
    
    fprintf(results, "Task3 %d %d\n\n", city_ref, closest_city);
}

/*
 *  Função:
 *    Task4
 *
 *  Descrição:
 *    Calcula e imprime a cidade externa mais próxima
 *    do cluster no qual pertence a cidade referência
 *    no ficheiro .results.
 *
 *  Argumentos:
 *    Tipo File que guarda o ficheiro .quests:
 *    FILE *quests
 *    
 *    Pointer para City:
 *    City *Cities
 *
 *    Inteiro com o numero de cidades existentes:
 *    int cities
 *
 *    Array de inteiros do tamanho do nºcidades:
 *    int *clusters
 *
 *    Guarda para cada cidade o cluster a que 
 *    pertence.
 *
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 *
 *    Inteiro com o numero de clusters existentes:
 *    int cluster_counter
 *
 *    Array de inteiros do tamanho do nºclusters:
 *    int *memo4
 *
 *    Guarda para cada cluster a cidade mais proxima
 *    deste.
 *  Argumentos:
 *    Tipo File que guarda o ficheiro .quests:
 *    FILE* quests
 * 
 *    CityMap que guarda as cidades:
 *    CityMap Cities
 *
 *    Inteiro com o numero de cidades:
 *    int cities
 *    
 *    Array de inteiros de raizes das respetivas cidades
 *    int *clusters
 *
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 * 
 *    Inteiro com o numero de clusters existentes:
 *    int cluster_counter
 * 
 *    Array para guardar distâncias já calculadas
 *    int *memo4
 *
 *  Valor que retorna:
 *    Nada.
 */
void Task4(FILE *quests,  CityMap Cities, Cluster clusters, int *memo4, FILE *results){
    int city_ref, cluster_ref, k = 0, x = 0, closest_city_cluster = -2;
    long long best_distance_cluster = -1;
    int cities = City_Total(Cities);
    int cluster_counter = Cluster_Total(clusters);
    
    if(fscanf(quests, " %d", &city_ref) != 1) exit(0);

   /*
    *  Confirma se é um caso particular no qual
    *  o output pertendido é -2.
    */
    if(cluster_counter == 1 || city_ref < 1 || city_ref > cities){
    fprintf(results, "Task4 %d -2\n\n", city_ref); 
    return;
    }
    cluster_ref = Cluster_GetRoot(clusters, city_ref -1);

   /*
    *  Procura na memoria se já existe a resposta pertendida
    *  para o cluster pertendido e em caso afirmativo
    *  imprime o resultado e encerra a função.
    */
    if(memo4[cluster_ref - 1] != 0){
        fprintf(results, "Task4 %d %d\n\n", city_ref, memo4[cluster_ref - 1]);
        return;
    }

   /*
    *  Faz uma procura em clusters incrementando
    *  inside para cada cidade existente no cluster de
    *  referência e outside para todas as outras cidades
    */
    int* inside_cities = malloc(cities * sizeof(int));
    int* outside_cities = malloc(cities * sizeof(int));
    if(inside_cities == NULL || outside_cities == NULL) exit(0);

    for(int i = 0; i < cities; i++){ 
        if(Cluster_GetRoot(clusters, i) != cluster_ref) outside_cities[k++] = i;
        else  inside_cities[x++] = i;
    }
    
    for(int i = 0; i < x; i++){
        int in_y = City_Gety(Cities, inside_cities[i]);
        int in_x = City_Getx(Cities, inside_cities[i]);        
        for(int j = 0; j < k; j++){
            long long dy = (long long) in_y - City_Gety(Cities, outside_cities[j]); 
            long long dx = (long long) in_x - City_Getx(Cities, outside_cities[j]); 
            long long distance_cluster = (dy*dy)+(dx*dx);
            if(best_distance_cluster == -1 || distance_cluster < best_distance_cluster || (distance_cluster == best_distance_cluster && City_GetNumber(Cities, outside_cities[j]) < closest_city_cluster)){
                best_distance_cluster = distance_cluster;
                closest_city_cluster = City_GetNumber(Cities, outside_cities[j]);
            }
        }
    
    }
    memo4[cluster_ref - 1] = closest_city_cluster;
    fprintf(results, "Task4 %d %d\n\n", city_ref, closest_city_cluster);

    free(outside_cities);
    free(inside_cities);
    
}

/*
 *  Função:
 *    Task5
 *
 *  Descrição:
 *    Dado um mapa de clusters calcula a árvore minima de modo
 *    a todos os clusters ficarem ligados. Imprime depois as ligações necessária
 *    e a respetiva distância no ficheiro .results
 *  Argumentos:
 *    Struct City que guarda as cidades:
 *    City *Cities
 *
 *    Inteiro com o numero de cidades:
 *    int cities
 *    
 *    Array de inteiros de raizes das respetivas cidades
 *    int *clusters
 * 
 *    Inteiro com o numero de clusters existentes:
 *    int cluster_counter
 *
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 * 
 *    Struct Connect que guarda as ligações:
 *    Connect *ligs
 *  Valor que retorna:
 *    Inteiro que guarda as ligações necessárias para criar a árvore
 *    int m
 */
int Task5(CityMap Cities, Cluster clusters, Connect ligs,  FILE *results){
    if(Cluster_Total(clusters) == 1){
        fprintf(results, "Task5 0.00\n\n");
        return 0;
    }
    ////////////////////////////////////////
    int arestas = BuildMST(Cities, clusters, ligs);

    // Imprime (quer tenha sido calculada agora ou reaproveitada da memória)
    double total = 0;
    for(int j = 0; j < arestas; j++){
    total += Connect_GetDist(ligs, j);
    }
    /////////////////////////////////////////////////////////////////////////////////
    fprintf(results, "Task5 %.2f\n", total);
    for(int j = 0; j < arestas; j++){
        fprintf(results, "%d %d %.2f\n", Connect_GetIn(ligs, j), Connect_GetOut(ligs, j), Connect_GetDist(ligs, j));
    }
    fprintf(results, "\n");

  return arestas; //retornar n de arestas. this will be important in the future ＞﹏＜
}

/*
 *  Função:
 *    Task5
 *
 *  Descrição:
 *    Dado o output da Task5 e uma cidade inicial calcula o ciclo
 *    ótimo de modo a percorrer todas as ligações. Calcula a distância extra
 *    ás ligações da Task5 necessária. Imprime depois as ligações
 *    e a respetiva distância no ficheiro .results
 *  Argumentos:
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 * 
 *    Inteiro que guarda a cidade inicial
 *    int Source
 * 
 *    Struct Connect que guarda as ligações:
 *    Connect *ligs
 * 
 *    Struct City que guarda as cidades:
 *    City *Cities
 *
 *    Inteiro com o numero de cidades:
 *    int cities
 *    
 *    Inteiro que guarda o número de ligações a serem feitas
 *    int arestas
 *  Valor que retorna:
 *    Nada
 */
void Task6(FILE *quests, FILE *results, Connect ligs, CityMap Cities, Cluster clusters,int cities, int arestas){
    int Source = 0;
    if(fscanf(quests, " %d", &Source) != 1 || Source < 1 || Source > cities){
        fprintf(results, "Task6 %d -2\n\n", Source);
        return;
    }

    if(Cluster_Total(clusters) == 1){
        fprintf(results, "Task6 0.00\n\n");
        return;
    }
    
    
    
    if(arestas == 0) arestas = BuildMST(Cities, clusters, ligs);


    //////////////////////////////ALOCAR ESPAÇO PARA AS LIGAÇÕES//////////////////////////////////// 
    /* 
    *   2*arestas + 2 porque cada aresta tem dois pontos
    *   mais 1 para o ponto inicial mais outro para marcar o fim (-1)
    */
    int **inOutA = malloc((arestas * 2 + 2) * sizeof(int*));
    int **inOut = malloc((arestas * 2 + 2) * sizeof(int*));
    if(inOutA == NULL || inOut == NULL) exit(0);
    
    for(int i = 0; i < (arestas * 2 + 2); i++){
        inOut[i] = malloc(2 * sizeof(int));
        inOutA[i] = malloc(2 * sizeof(int));
        if(inOut[i] == NULL || inOutA[i] == NULL) exit(0);
    }
    double *distances = malloc((arestas * 2 + 2) * sizeof(double));
    double *distancesA = malloc((arestas * 2 + 2) * sizeof(double));
    if(distances == NULL  || distancesA == NULL) exit(0);
    //////////////////////////////////////////////////////////////////////////////////////////////////

    /////////////////////INICIALIZAÇÃO DAS VARIÁVEIS NECESSÁRIAS PARA A BITMASK///////////////////////
    //A bitmask está explicada na função Hamilton

    int larg = 2 * arestas + 1; /*número máximo que o idx pode ter, 
    2 pontas por cada aresta mais cidade inicial*/

    //Só se usa a bitmask se o mapa tiver menos que 18 arestas devido á sua complexidade espacial
    //(apesar do professor ter dito que o máximo seria 16 clusters -> 15 arestas)
    double *nononoyoualreadyexist = NULL; //nome fácil de escrever e memorizar ("seen" já estava ocupado)
    if(arestas <= 17){
    /*
    * Precisamos de array com posições suficientes para guardar todas as combinações de idx com mask
    *logo o array tem de ter tamanho = valormax(idx)*valormax(mask)= 2^arestas*larg
    */
    long long tam = ((long long)1 << arestas /*2^arestas*/) * larg;
    nononoyoualreadyexist = malloc(tam * sizeof(double));
    if(nononoyoualreadyexist == NULL) exit(0);
    //vai ser usado para guardar minimos portanto inicializa-se com o valor máximo
    for(long long i = 0; i < tam; i++) nononoyoualreadyexist[i] = DBL_MAX;
    }
    ///////////////////////////////////////////////////////////////////////////////////////////////////

    //calcular já uma distância boa de inicio para cortar trabalho depois
    double bestD = GreedyPath(ligs, Source, Source, Cities, 0, inOut, distances, 0);

    Hamilton(arestas, ligs, Cities, Source, Source, &bestD, 0, inOut, distances, inOutA, distancesA, 0, 0, 2*arestas, larg, nononoyoualreadyexist);

    fprintf(results, "Task6 %.2f\n", bestD);
    for(int i = 0; inOut[i][0] != -1; i++) fprintf(results, "%d %d %.2f\n", inOut[i][0], inOut[i][1], distances[i]);
    fprintf(results, "\n");

    
    for(int i = 0; i < (arestas * 2 + 2); i++) {
        free(inOut[i]);
        free(inOutA[i]);
    }
    free(inOutA);
    free(inOut);
    free(distances);
    free(distancesA);
    free(nononoyoualreadyexist);
    return;

}
