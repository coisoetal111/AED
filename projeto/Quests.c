#include "tasks.h"
#include "Quests.h"

/*
 *  Função:
 *    QuestMan
 *
 *  Descrição:
 *    Imprime o número de clusters existentes
 *    no ficheiro .results.
 *  Argumentos:
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 * 
 *    Tipo File que guarda o ficheiro .quests:
 *    FILE* quests
 *    
 *    Struct SortedCity que guarda as cidades ordenadas por cluster:
 *    SortedCity *SortedCities
 * 
 *    Inteiro com o numero de clusters existentes:
 *    int cluster_counter
 *
 *    Inteiro com o numero de cidades:
 *    int cities
 * 
 *    Array de inteiros de raizes das respetivas cidades
 *    int *clusters
 *    
 *    City que guarda as cidades:
 *    City *Cities
 * 
 *    Struct Connect que guarda as ligações:
 *    Connect *ligs
 * 
 *    Array para guardar distâncias já calculadas
 *    int *memo4
 *    
 *
 *  Valor que retorna:
 *    Nada.
 */
void QuestsMan(FILE* results, FILE* quests, SortedCity *SortedCities, int cluster_counter, int cities, int* clusters, City *Cities, Connect *ligs, int *memo4, double **memo6){
    int h, quest = 0, arestas = 0, Source = 0;
    while ((fscanf(quests, " Task%d", &quest) == 1)){
        switch (quest){
            case 1:
                Task1(cluster_counter, results);
                break;
            case 2:
                 Task2(SortedCities, cluster_counter, cities, results);
                 break;
            case 3:
                Task3(quests, Cities, cities, clusters, results, cluster_counter);
                break;
            case 4:
                Task4(quests, Cities, cities, clusters, results, cluster_counter, memo4);
                break;
            case 5:
                arestas = Task5(Cities, cities, clusters, cluster_counter, results, ligs);
                break;
            case 6:
                if((fscanf(quests, " %d", &Source) == 1) && arestas > 0 && Source >= 1 && Source <= cities)
                    Task6(results, Source, ligs, Cities, cities, arestas, memo6);
                else fprintf(results, "Task6 %d -2\n\n", Source);
                break;
        }
         while((h = fgetc(quests)) != '\n' && h != EOF);
    }
    return;
}