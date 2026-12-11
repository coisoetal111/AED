#ifndef QUESTS_H
#define QUESTS_H
#include <stdio.h>
#include "City.h"
#include "Cluster.h"
#include "Connect.h"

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
 *    Cluster que guarda as raízes de cada cidade:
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
void QuestsMan(FILE *results, FILE *quests, Cluster clusters, CityMap Cities, Connect ligs, int *memo4);

#endif