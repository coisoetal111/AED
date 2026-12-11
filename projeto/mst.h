#ifndef MST_H
#define MST_H
#include "City.h"
#include "Connect.h"

/*
 *  Função:
 *    BuildMST
 *
 *  Descrição:
 *    Garante que a árvore mínima que liga os clusters está guardada
 *    no TAD Connect. Se ainda não foi calculada, corre o Prim e guarda
 *    apenas as arestas que unem cidades de clusters diferentes, com
 *    city_in < city_out, e ordena-as. Se já existir, reaproveita-a.
 *
 *  Argumentos:
 *    CityMap que guarda as cidades:
 *    CityMap Cities
 *
 *    Cluster que guarda as raízes de cada cidade:
 *    Cluster clusters
 *
 *    Struct Connect onde se guardam as ligações:
 *    Connect ligs
 *
 *  Valor que retorna:
 *    Inteiro com o número de arestas da árvore.
 */
int BuildMST(CityMap Cities, Cluster clusters, Connect ligs);

#endif