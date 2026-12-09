#include <stdlib.h>
#include <limits.h>
#include <math.h>
#include "mst.h"

long long dist2(CityMap Cities, int idx_a, int idx_b, Cluster clusters){
  int num_a = City_GetNumber(Cities, idx_a);
  int num_b = City_GetNumber(Cities, idx_b);
  if(Cluster_GetRoot(clusters, num_a - 1) == Cluster_GetRoot(clusters, num_b - 1)) return 0;

  long long dx = (long long)City_Getx(Cities, idx_a) - City_Getx(Cities, idx_b);
  long long dy = (long long)City_Gety(Cities, idx_a) - City_Gety(Cities, idx_b);
  return dx * dx + dy * dy;
}

// Prim sobre as cidades: p[i] = pai de i, w[i] = distância² ao pai.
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