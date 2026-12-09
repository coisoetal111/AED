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
 * 
 *    Array de inteiros de raizes das respetivas cidades
 *    Cluster clusters
 *    
 *    CityMap que guarda as cidades:
 *    CityMap Cities
 * 
 *    Struct Connect que guarda as ligações:
 *    Connect ligs
 * 
 *    Array para guardar distâncias já calculadas
 *    int *memo4
 *    
 *
 *  Valor que retorna:
 *    Nada.
 */
void QuestsMan(FILE *results, FILE *quests, Cluster clusters, CityMap Cities, Connect ligs, int *memo4){
    int h, quest = 0, arestas = 0;
    int cities = City_Total(Cities);
    while ((fscanf(quests, " Task%d", &quest) == 1)){
        switch (quest){
            case 1:
                Task1(clusters, results);
                break;
            case 2:
                 Task2(clusters, results);
                 break;
            case 3:
                Task3(quests, Cities, clusters, results);
                break;
            case 4:
                Task4(quests, Cities, clusters, memo4, results);
                break;
            case 5:
                arestas = Task5(Cities, clusters, ligs, results);
                break;
            case 6:
                
                Task6(quests, results, ligs, Cities, clusters, cities, arestas);
                
                break;
        }
         while((h = fgetc(quests)) != '\n' && h != EOF);
    }
    return;
}