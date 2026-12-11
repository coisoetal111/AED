#ifndef CLUSTER_H
#define CLUSTER_H

#include <stdio.h>

/* Ponteiro opaco para o conjunto de cidades */
typedef struct ClusterSet *Cluster;

/*
 *  Função:
 *    Create_Clusters
 *
 *  Descrição:
 *    Construtor do TAD Cluster. Aloca o contentor, o array de raízes e o
 *    array de cidades ordenadas. Termina o programa se a alocação falhar.
 *
 *  Argumentos:
 *    Número de cidades:
 *    int cities
 *
 *  Valor que retorna:
 *    Cluster alocado.
 */
Cluster Create_Clusters(int cities);

/*
 *  Função:
 *    Destroy_Clusters
 *
 *  Descrição:
 *    Destruidor do TAD Cluster. Liberta os arrays e o contentor.
 *    Não faz nada se o apontador for NULL.
 *
 *  Argumentos:
 *    Cluster a libertar:
 *    Cluster cl
 *
 *  Valor que retorna:
 *    Nada.
 */
void Destroy_Clusters(Cluster cl);

/*
 *  Função:
 *    Cluster_Build
 *
 *  Descrição:
 *    Constrói os clusters: lê as ligações do ficheiro .map (WCQU),
 *    ordena as cidades por cluster (SortedCityMan) e conta o número
 *    de clusters (ClusterMan).
 *
 *  Argumentos:
 *    Cluster a preencher:
 *    Cluster cl
 *
 *    Tipo File que guarda o ficheiro .map:
 *    FILE *map
 *
 *    Número de ligações a ler:
 *    int operations
 *
 *  Valor que retorna:
 *    Nada.
 */
void Cluster_Build(Cluster cl, FILE *map, int operations);

/*
 *  Função:
 *    Cluster_GetRoot, Cluster_GetSortedCityNumber, Cluster_GetSortedClusterRoot
 *
 *  Descrição:
 *    Getters da TAD Cluster. Devolvem, respetivamente,  a raiz do cluster da cidade na posição idx
 *    (número da cidade - 1), o número da cidade para a posição idx do array ordenado por cluster e a
 *    raiz do seu cluster para a posição idx do array ordenado por cluster também.
 *
 *  Argumentos:
 *    Cluster cl, int idx
 *
 *  Valor que retorna:
 *    Inteiro com o valor pedido.
 */
int Cluster_GetRoot(Cluster cl, int idx);
int Cluster_GetSortedCityNumber(Cluster cl, int idx);
int Cluster_GetSortedClusterRoot(Cluster cl, int idx);

/*
 *  Funções:
 *    Cluster_Total, Cluster_TotalCities
 *
 *  Descrição:
 *    Getters do TAD Cluster. Devolvem o número de clusters e o número
 *    de cidades, respetivamente.
 *
 *  Argumentos:
 *    Cluster cl
 *
 *  Valor que retorna:
 *    Inteiro com o valor pedido.
 */
int Cluster_TotalCities(Cluster cl);
int Cluster_Total(Cluster cl);

#endif