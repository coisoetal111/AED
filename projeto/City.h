#ifndef CITY_H
#define CITY_H

#include "Cluster.h"
#include <stdio.h>

/* Ponteiro opaco para o conjunto de cidades */
typedef struct Cities *CityMap;

/*
 *  Função:
 *    Create_Cities
 *
 *  Descrição:
 *    Construtor do TAD CityMap. Aloca o contentor e o bloco contíguo
 *    de cidades, inicializado a 0 (calloc). Termina o programa se
 *    a alocação falhar.
 *
 *  Argumentos:
 *    Número de cidades:
 *    int num_cities
 *
 *  Valor que retorna:
 *    CityMap alocado.
 */
CityMap Create_Cities(int num_cities);

/*
 *  Função:
 *    Destroy_Cities
 *
 *  Descrição:
 *    Destruidor do TAD CityMap. Liberta a lista de cidades e o contentor.
 *
 *  Argumentos:
 *    CityMap a libertar:
 *    CityMap c
 *
 *  Valor que retorna:
 *    Nada.
 */
void    Destroy_Cities(CityMap c);

/* Getters */
/*
 *  Funções:
 *    City_Getx, City_Gety, City_GetNumber, City_GetCluster_root
 *
 *  Descrição:
 *    Getters do TAD CityMap. Devolvem, respetivamente, a coordenada x,
 *    a coordenada y, o número e a raiz do cluster da cidade na posição idx.
 *    O idx é a posição no CityMap (número da cidade - 1).
 *
 *  Argumentos:
 *    CityMap que guarda as cidades:
 *    CityMap c
 *
 *    Posição da cidade:
 *    int idx
 *
 *  Valor que retorna:
 *    Inteiro com o valor pedido.
 */
int City_Getx(CityMap c, int idx);
int City_Gety(CityMap c, int idx);
int City_GetNumber(CityMap c, int idx);
int City_GetCluster_root(CityMap c, int idx);

/*
 *  Função:
 *    City_Total
 *
 *  Descrição:
 *    Devolve o número total de cidades do CityMap.
 *
 *  Argumentos:
 *    CityMap que guarda as cidades:
 *    CityMap c
 *
 *  Valor que retorna:
 *    Inteiro com o número de cidades.
 */
int City_Total(CityMap c);

/*
 *  Função:
 *    City_Read_FILE
 *
 *  Descrição:
 *    Lê do ficheiro .position as coordenadas de todas as cidades e
 *    preenche o CityMap, guardando também a raiz do cluster de cada uma.
 *    Termina o programa se uma linha for inválida, se o número da cidade
 *    ou as coordenadas estiverem fora dos limites, ou se uma cidade
 *    aparecer repetida.
 *
 *  Argumentos:
 *    Tipo File que guarda o ficheiro .position:
 *    FILE *position
 *
 *    CityMap a preencher:
 *    CityMap c
 *
 *    Valores máximos permitidos para x e y:
 *    int X_max, int Y_max
 *
 *    Cluster que guarda as raízes de cada cidade:
 *    Cluster cl
 *
 *  Valor que retorna:
 *    Nada.
 */
void   City_Read_FILE(FILE *position, CityMap c, int X_max, int Y_max, Cluster cl);

#endif