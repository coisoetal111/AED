#include <stdlib.h>
#include "Connect.h"

struct Connect{
    double distance;
    int City_in;
    int City_out;
    int seen;
};

struct Connections{
    struct Connect *list;
    int total; //no fim é o numero de ligações efetivamente adicionadas nºcluster-1 tamanho max sempre
    int capacity;
};

int cmpConnect(const void *x, const void *y){
  struct Connect *l = (struct Connect *)x;
  struct Connect *r = (struct Connect *)y;
  if (l->City_in != r->City_in) return l->City_in - r->City_in;
  return l->City_out - r->City_out;
}

Connect Create_Connections(int max_edges){
    Connect cn = (Connect) malloc(sizeof(struct Connections));
    if (cn == NULL) exit(0);

    cn->list = (struct Connect *) malloc(max_edges * sizeof(struct Connect));
    if (cn->list == NULL) {
        free(cn);
        exit(0);
    }
    cn->total = 0;
    cn->capacity = max_edges;
    return cn;
}

void Destroy_Connections(Connect cn){
    if (cn == NULL) return;
    free(cn->list);
    free(cn);
}

void Connect_Add(Connect cn, int city_in, int city_out, double distance){
    if (cn == NULL || cn->total >= cn->capacity) exit(0);
    cn->list[cn->total].City_in = city_in;
    cn->list[cn->total].City_out = city_out;
    cn->list[cn->total].distance = distance;
    cn->list[cn->total].seen = 0;
    cn->total++;
}

void Connect_Sort(Connect cn){
    if (cn == NULL || cn->total <= 1) return;
    qsort(cn->list, cn->total, sizeof(struct Connect), cmpConnect);
}

void ResetLigs(Connect cn){
    if (cn == NULL) return;
    for (int i = 0; i < cn->total; i++) {
        cn->list[i].seen = 0;
    }
}

int    Connect_Total(Connect cn){ return cn->total; }
int    Connect_GetIn(Connect cn, int idx){ return cn->list[idx].City_in; }
int    Connect_GetOut(Connect cn, int idx){ return cn->list[idx].City_out; }
double Connect_GetDist(Connect cn, int idx){ return cn->list[idx].distance; }
int    Connect_IsSeen(Connect cn, int idx){ return cn->list[idx].seen; }

void Connect_SetSeen(Connect cn, int idx, int seen){
    if (cn == NULL || idx < 0 || idx >= cn->total) exit(0);
    cn->list[idx].seen = seen;
}