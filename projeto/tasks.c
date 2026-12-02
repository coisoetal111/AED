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
#include "tasks.h" 
#include "prim.h"
#include "ciclo.h"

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
void Task1(int cluster_counter, FILE* results){

    fprintf(results, "Task1 %d\n\n", cluster_counter);
    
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

void Task2(SortedCity *SortedCities, int cluster_counter, int cities, FILE* results){

    fprintf(results, "Task2 %d", cluster_counter);
    if(cluster_counter == cities){ 
        for(int i = 1; i <= cities; i++) fprintf(results, "\nCluster: %d", i);
        fprintf(results, "\n\n");
        return;
    }
    int j = 0;
    for(int i = 0; i < cities; i++){
        if(SortedCities[i].cluster_root != j){
            j = SortedCities[i].cluster_root;
            fprintf(results, "\nCluster:");
        }
        fprintf(results, " %d", SortedCities[i].city_number);
    }
    fprintf(results, "\n\n");

    return;
}

<<<<<<< HEAD
=======

>>>>>>> fca13e2 (coments)
/*
 *  Função:
 *    Task3
 *
 *  Descrição:
<<<<<<< HEAD
 *    Imprime a cidade de referência e a mais
 *    perto desta no ficheiro .results.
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
=======
 *    Calcula e imprime a cidade mais próxima
 *    de uma cidade referência
 *    no ficheiro .results.
 *  Argumentos:
 *    Tipo File que guarda o ficheiro .quests:
 *    FILE* quests
 * 
 *    City que guarda as cidades:
 *    City *Cities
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
>>>>>>> fca13e2 (coments)
 *    Inteiro com o numero de clusters existentes:
 *    int cluster_counter
 *
 *  Valor que retorna:
 *    Nada.
 */
void Task3(FILE *quests, City *Cities, int cities, int *clusters, FILE *results, int cluster_counter){
    
    int city_ref, cluster_ref;
    long long best_distance = -1; //nao existe ainda nao foi encontrado
    int closest_city = -2; //mesmo motivo que acima mas caso tudo pertença ao mesmo cluster ja temos que é -2 como pedido
    if(fscanf(quests, " %d", &city_ref) != 1) exit(0);
    
    if(cluster_counter == 1 || city_ref < 1 || city_ref > cities){
    fprintf(results, "Task3 %d -2\n\n", city_ref); 
    return;
    }
    if(city_ref >= 1 && city_ref <= cities){ 
        cluster_ref = clusters[city_ref - 1];
        for(int i = 0; i < cities;i++){
            if(clusters[i] == cluster_ref) continue;
            long long dy = Cities[city_ref -1].y - Cities[i].y; 
            long long dx = Cities[city_ref -1].x - Cities[i].x;
            long long distance = (dy*dy)+(dx*dx);
            if(best_distance == -1 || distance < best_distance){ //primeira vez ou comparando
            best_distance = distance;
            closest_city = Cities[i].city_number;
            }
        }
    }
    
    fprintf(results, "Task3 %d %d\n\n", city_ref, closest_city);
}

/*
 *  Função:
 *    Task4
 *
 *  Descrição:
<<<<<<< HEAD
 *    Imprime a cidade de referência e a cidade mais
 *    perto do cluster de referência no ficheiro .results.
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
=======
 *    Calcula e imprime a cidade externa mais próxima
 *    do cluster no qual pertence a cidade referência
 *    no ficheiro .results.
 *  Argumentos:
 *    Tipo File que guarda o ficheiro .quests:
 *    FILE* quests
 * 
 *    City que guarda as cidades:
 *    City *Cities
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
>>>>>>> fca13e2 (coments)
 *  Valor que retorna:
 *    Nada.
 */
void Task4(FILE* quests, City *Cities, int cities, int *clusters, FILE* results, int cluster_counter, int *memo4){
    int city_ref, cluster_ref, k = 0, x = 0, closest_city_cluster = -2;
    long long best_distance_cluster = -1;
    
    if(fscanf(quests, " %d", &city_ref) != 1) exit(0);
    if(cluster_counter == 1 || city_ref < 1 || city_ref > cities){
    fprintf(results, "Task4 %d -2\n\n", city_ref); 
    return;
    }
    cluster_ref = clusters[city_ref -1];
    if(memo4[cluster_ref] != 0){
        fprintf(results, "Task4 %d %d\n\n", city_ref, memo4[cluster_ref]);
        return;
    }
    int* inside_cities = malloc(cities * sizeof(int));
    int* outside_cities = malloc(cities * sizeof(int));

    for(int i = 0; i < cities; i++){ 
        if(clusters[i] != cluster_ref) outside_cities[k++] = i;
        else  inside_cities[x++] = i;
    }
    
    for(int i = 0; i < x; i++){        
        for(int j = 0; j < k; j++){
            if(clusters[outside_cities[j]] == cluster_ref) continue;
                long long dy = Cities[inside_cities[i]].y - Cities[outside_cities[j]].y; 
                long long dx = Cities[inside_cities[i]].x - Cities[outside_cities[j]].x;
                long long distance_cluster = (dy*dy)+(dx*dx);
                if(best_distance_cluster == -1 || distance_cluster < best_distance_cluster || (distance_cluster == best_distance_cluster && Cities[outside_cities[j]].city_number < closest_city_cluster)){
                    best_distance_cluster = distance_cluster;
                    closest_city_cluster = Cities[outside_cities[j]].city_number;
                }
        }
    
    }
    memo4[cluster_ref] = closest_city_cluster;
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
int Task5(City *Cities, int cities, int *cluster, int cluster_counter, FILE *results, Connect *ligs) {
    if(cluster_counter == 1){
    fprintf(results, "Task5 0.00\n\n"); 
    return 0;
    }  
  int *p = malloc(cities * sizeof(int));
  long long *w = malloc(cities * sizeof(long long));
  if (p == NULL || w == NULL) exit(0);

  prim(Cities, cities, cluster, p, w);

  // guardar só as ligações que unem clusters diferentes
  int m = 0;
  double total = 0;
  for (int i = 0; i < cities; i++) {
    if (p[i] != -1 && cluster[i] != cluster[p[i]]) {
      int u = i + 1, v = p[i] + 1;
      ligs[m].City_in  = u < v ? u : v;
      ligs[m].City_out = u < v ? v : u;
      ligs[m].distance = sqrt((double)w[i]);
      ligs[m].seen = 0;
      total += ligs[m].distance;
      m++;
    }
  }
  ligs[m].seen = -1; //fim da lista. this will be important in the future ＞﹏＜
  qsort(ligs, m, sizeof(Connect), cmpConnect);

  fprintf(results, "Task5 %.2f\n", total);
  for (int j = 0; j < m; j++) fprintf(results, "%d %d %.2f\n", ligs[j].City_in, ligs[j].City_out, ligs[j].distance);
  fprintf(results, "\n");
  free(p);
  free(w);
  return m; //retornar n de arestas. this will be important in the future ＞﹏＜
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
void Task6(FILE *results, int Source, Connect *ligs, City *Cities, int cities, int arestas) {
    
    int **inOutA = malloc((arestas * 2 + 2) * sizeof(int*));
    
    int **inOut = malloc((arestas * 2 + 2) * sizeof(int*));
    for (int i = 0; i < (arestas * 2 + 2); i++) {
        inOut[i] = malloc(2 * sizeof(int));
        inOutA[i] = malloc(2 * sizeof(int));
        inOutA[i][0] = -1;
        inOutA[i][1] = -1;
    }
    double *distances = malloc((arestas * 2 + 2) * sizeof(double));
    double *distancesA = malloc((arestas * 2 + 2) * sizeof(double));

    double bestD = GreedyPath(ligs, Source, Source, Cities, cities, 0, inOut, distances, 0);

    Hamilton(arestas, ligs, Cities, Source, Source, &bestD, cities, 0, inOut, distances, inOutA, distancesA, 0);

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
    return;

}
