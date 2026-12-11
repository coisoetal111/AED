#ifndef TASKS_H
#define TASKS_H
#include <stdio.h>
#include "City.h"
#include "Cluster.h"
#include "Connect.h"

/*
 *  Função:
 *    Task1
 *
 *  Descrição:
 *    Imprime o número de clusters existentes
 *    no ficheiro .results.
 *
 *  Argumentos:
 *    Cluster que guarda as raízes de cada cidade:
 *    Cluster clusters
 *
 *    Serve para obter o numero de clusters.
 *
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 *
 *  Valor que retorna:
 *    Nada.
 */
void Task1(Cluster clusters, FILE *results);

/*
 *  Função:
 *    Task2
 *
 *  Descrição:
 *    Imprime as cidades pertencentes a cada cluster
 *    no ficheiro .results.
 *  Argumentos:
 *    Cluster que guarda as raízes de cada cidade:
 *    Cluster clusters
 *
 *    Serve para obter oo numero de clusters e de cidades
 *
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 *
 *  Valor que retorna:
 *    Nada.
 */
void Task2(Cluster clusters, FILE *results);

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
 *    Serve para dar varias valores necessários para a task
 *
 *    Cluster que guarda as raízes de cada cidade:
 *    Cluster clusters
 *
 *    Serve para dar varias valores necessários para a task
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 *
 *  Valor que retorna:
 *    Nada.
 */
void Task3(FILE *quests, CityMap Cities, Cluster clusters, FILE *results);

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
 *    CityMap que guarda as cidades:
 *    CityMap Cities
 *
 *    Serve para dar varias valores necessários para a task
 *
 *    Cluster que guarda as raízes de cada cidade:
 *    Cluster clusters
 *
 *    Serve para dar varias valores necessários para a task
 *
 *    Array de inteiros do tamanho do nºclusters:
 *    int *memo4
 *
 *    Guarda para cada cluster a cidade mais proxima
 *    deste.
 *
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 *
 *  Valor que retorna:
 *    Nada.
 */
void Task4(FILE *quests,  CityMap Cities, Cluster clusters, int *memo4, FILE *results);

/*
 *  Função:
 *    Task5
 *
 *  Descrição:
 *    Dado um mapa de clusters calcula a árvore minima de modo
 *    a todos os clusters ficarem ligados. Imprime depois as ligações necessária
 *    e a respetiva distância no ficheiro .results
 *  Argumentos:
 *    CityMap que guarda as cidades:
 *    CityMap Cities
 *
 *    Serve para dar varias valores necessários para a task
 *
 *    Cluster que guarda as raízes de cada cidade:
 *    Cluster clusters
 *
 *    Serve para dar varias valores necessários para a task
 *
 *    Struct Connect que guarda as ligações:
 *    Connect ligs
 *
 *    Serve para dar varias valores necessários para a task
 *
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 * 
 *  Valor que retorna:
 *    Inteiro com o número de arestas da árvore.
 */
int  Task5(CityMap Cities, Cluster clusters, Connect ligs,  FILE *results);

/*
 *  Função:
 *    Task6
 *
 *  Descrição:
 *    Dado o output da Task5 e uma cidade inicial calcula o ciclo
 *    ótimo de modo a percorrer todas as ligações. Calcula a distância extra
 *    ás ligações da Task5 necessária. Imprime depois as ligações
 *    e a respetiva distância no ficheiro .results
 *  Argumentos:
 *    Tipo File que guarda o ficheiro .quests:
 *    FILE* quests
 *
 *    Tipo File que guarda o ficheiro .results:
 *    FILE* results
 *
 *    CityMap que guarda as cidades:
 *    CityMap Cities
 *
 *    Serve para dar varias valores necessários para a task
 *
 *    Cluster que guarda as raízes de cada cidade:
 *    Cluster clusters
 *
 *    Serve para dar varias valores necessários para a task
 *
 *    Struct Connect que guarda as ligações:
 *    Connect ligs
 *
 *    Serve para dar varias valores necessários para a task
 *    
 *    Inteiro que guarda o número de ligações a serem feitas
 *    int arestas
 *  Valor que retorna:
 *    Nada
 */
void Task6(FILE *quests, FILE *results, Connect ligs, CityMap Cities, Cluster clusters, int arestas);

#endif