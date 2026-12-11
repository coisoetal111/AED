#ifndef CICLO_H
#define CICLO_H
#include "City.h"
#include "Connect.h"

/*
 *  Função:
 *    UpdateBestPath
 *
 *  Descrição:
 *    Copia o caminho que está a ser construído (inOutA e distancesA)
 *    para o array do melhor caminho encontrado até agora (inOut e distances).
 *    Só copia as primeiras "iteration" posições.
 *
 *  Argumentos:
 *    Array de pares (cidade de partida, cidade de chegada) do melhor caminho:
 *    int **inOut
 *
 *    Array com as distâncias de cada troço do melhor caminho:
 *    double *distances
 *
 *    Array de pares do caminho atual (origem da cópia):
 *    int **inOutA
 *
 *    Array com as distâncias do caminho atual (origem da cópia):
 *    double *distancesA
 *
 *    Número de troços a copiar:
 *    int iteration
 *
 *  Valor que retorna:
 *    Nada.
 */
void UpdateBestPath(int **inOut, double *distances, int **inOutA, double *distancesA, int iteration);

/*
 *  Função:
 *    Hamilton
 *
 *  Descrição:
 *    Versão modificada dos caminhos de Hamilton. Percorre recursivamente
 *    todas as ordens e sentidos possíveis de atravessar as arestas da MST
 *    e volta à cidade inicial, guardando o ciclo de menor distância.
 *    Corta ramos que já excedem a melhor distância (bestD) e, quando
 *    existe bitmask, ramos que já foram atingidos com menor distância
 *    no mesmo estado (mask, idx). O funcionamento da bitmask está
 *    explicado no comentário dentro da função.
 *
 *  Argumentos:
 *    Número de arestas que ainda faltam percorrer:
 *    int arestas
 *
 *    Struct Connect que guarda as ligações (arestas da MST):
 *    Connect ligs
 *
 *    CityMap que guarda as cidades:
 *    CityMap Cities
 *
 *    Cidade onde nos encontramos neste momento:
 *    int Source
 *
 *    Cidade inicial, onde o ciclo tem de terminar:
 *    int primeSource
 *
 *    Apontador para a melhor distância encontrada até agora:
 *    double *bestD
 *
 *    Distância percorrida até ao momento:
 *    double distance
 *
 *    Arrays do melhor caminho (pares de cidades e distâncias):
 *    int **inOut, double *distances
 *
 *    Arrays do caminho atual em construção:
 *    int **inOutA, double *distancesA
 *
 *    Posição atual nos arrays de caminho:
 *    int iteration
 *
 *    Bitmask das arestas já percorridas:
 *    int mask
 *
 *    Ponta da aresta em que estamos (2*k = city_in, 2*k+1 = city_out):
 *    int idx
 *
 *    Número máximo de valores do idx (2*arestas + 1):
 *    int larg
 *
 *    Array com as menores distâncias já vistas para cada (mask, idx),
 *    ou NULL se a bitmask não for usada:
 *    double *nononoyoualreadyexist
 *
 *  Valor que retorna:
 *    1 se encontrou um caminho melhor que o anterior, 0 caso contrário.
 */
int Hamilton(int arestas, Connect ligs, CityMap Cities, int Source, int primeSource, double *bestD, double distance, int **inOut, double* distances, int **inOutA, double* distancesA, int iteration, int mask, int idx, int larg, double *nononoyoualreadyexist);

/*
 *  Função:
 *    GreedyPath
 *
 *  Descrição:
 *    Calcula um ciclo "bom" (não necessariamente ótimo) que passa por todas
 *    as arestas da MST. Em cada passo vai para a ponta mais próxima de uma
 *    aresta ainda não percorrida, atravessa-a e repete a partir da outra ponta.
 *    Quando já não há arestas por percorrer volta à cidade inicial.
 *    O resultado serve de limite superior inicial (bestD) para o Hamilton.
 *    No fim marca o fim do array com -1 e repõe as flags "seen" a 0.
 *
 *  Argumentos:
 *    Struct Connect que guarda as ligações:
 *    Connect ligs
 *
 *    Cidade onde nos encontramos:
 *    int Source
 *
 *    Cidade inicial:
 *    int primeSource
 *
 *    CityMap que guarda as cidades:
 *    CityMap Cities
 *
 *    Distância acumulada até ao momento:
 *    double distance
 *
 *    Arrays onde se guarda o caminho (pares de cidades e distâncias):
 *    int **inOut, double *distances
 *
 *    Posição atual nos arrays:
 *    int iteration
 *
 *  Valor que retorna:
 *    Double com a distância total do ciclo calculado.
 */
double GreedyPath(Connect ligs, int Source, int primeSource, CityMap Cities, double distance, int **inOut, double *distances, int iteration);
#endif