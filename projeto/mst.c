#include <stdlib.h>
#include <limits.h>
#include <math.h>
#include "mst.h"

/*
 *  Função:
 *    dist2
 *
 *  Descrição:
 *    Calcula o quadrado da distância entre duas cidades, para evitar
 *    raízes quadradas e erros de vírgula flutuante nas comparações.
 *    Se as duas cidades pertencerem ao mesmo cluster devolve 0, tratando
 *    cada cluster como um único ponto para a MST.
 *
 *  Argumentos:
 *    CityMap que guarda as cidades:
 *    CityMap Cities
 *
 *    Posições das duas cidades:
 *    int idx_a, int idx_b
 *
 *    Cluster que guarda as raízes de cada cidade:
 *    Cluster clusters
 *
 *  Valor que retorna:
 *    Long long com a distância ao quadrado, ou 0 se estiverem no mesmo cluster.
 */
long long dist2(CityMap Cities, int idx_a, int idx_b, Cluster clusters){
  int num_a = City_GetNumber(Cities, idx_a);
  int num_b = City_GetNumber(Cities, idx_b);
  if(Cluster_GetRoot(clusters, num_a - 1) == Cluster_GetRoot(clusters, num_b - 1)) return 0;

  long long dx = (long long)City_Getx(Cities, idx_a) - City_Getx(Cities, idx_b);
  long long dy = (long long)City_Gety(Cities, idx_a) - City_Gety(Cities, idx_b);
  return dx * dx + dy * dy;
}

/*
 *  Função:
 *    prim
 *
 *  Descrição:
 *    Algoritmo de Prim sobre todas as cidades, começando na cidade de
 *    posição 0. Como a distância entre cidades do mesmo cluster é 0, a
 *    árvore resultante liga os clusters entre si com custo mínimo.
 *
 *  Argumentos:
 *    CityMap que guarda as cidades:
 *    CityMap Cities
 *
 *    Cluster que guarda as raízes de cada cidade:
 *    Cluster clusters
 *
 *    Array onde se guarda o pai de cada cidade na árvore (-1 se não tiver):
 *    int p[]
 *
 *    Array onde se guarda a distância ao quadrado de cada cidade ao seu pai:
 *    long long w[]
 *
 *  Valor que retorna:
 *    Nada.
 */
void prim(CityMap Cities, Cluster clusters, int p[], long long w[]){
  int cities = City_Total(Cities);
  char *naArvore = calloc(cities, 1);
  if(naArvore == NULL) exit(0);

  for(int i = 0; i < cities; i++){
    w[i] = LLONG_MAX;
    p[i] = -1;
  }
  w[0] = 0;

  for(int k = 0; k < cities; k++){
    // escolher a cidade fora da árvore com menor w
    int v = -1;
    for(int i = 0; i < cities; i++) if(!naArvore[i] && (v == -1 || w[i] < w[v])) v = i;

    naArvore[v] = 1;

    // atualizar as restantes com a distância a v
    for(int i = 0; i < cities; i++){
      if(!naArvore[i]) {
        long long d = dist2(Cities, v, i, clusters);
        if(d < w[i]){
          w[i] = d;
          p[i] = v;
        }
      }
    }
  }
  free(naArvore);
}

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
int BuildMST(CityMap Cities, Cluster clusters, Connect ligs){
  int m = Connect_Total(ligs);

  // Se ainda não foi calculada, corre o Prim e preenche o TAD Connect
  if(m == 0){
    int cities = City_Total(Cities);
    int *p = malloc(cities * sizeof(int));
    long long *w = malloc(cities * sizeof(long long));
    if(p == NULL || w == NULL) exit(0);

    prim(Cities, clusters, p, w);

    for(int i = 0; i < cities; i++){
      if(p[i] != -1 && Cluster_GetRoot(clusters, i) != Cluster_GetRoot(clusters, p[i])){
        int u = i + 1, v = p[i] + 1;
        int city_in  = (u < v) ? u : v;
        int city_out = (u < v) ? v : u;
        double d = sqrt((double)w[i]);

        Connect_Add(ligs, city_in, city_out, d);
      }
    }

    Connect_Sort(ligs);
    free(p);
    free(w);
    m = Connect_Total(ligs);
  }

  return m;
}