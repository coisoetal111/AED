#include <stdlib.h>
#include "City.h"

/* A tua struct original, intacta */
struct City{
    int x;
    int y;
    int city_number;
    int cluster_root;
};

/* O contentor opaco que guarda o bloco contíguo de structs City */
struct Cities{
    struct City *list;
    int total;
};

/* Construtor e Destruidor */
CityMap Create_Cities(int num_cities){
    CityMap c = (CityMap) malloc(sizeof(struct Cities));
    if(c == NULL) exit(0);

    c->list = (struct City *) calloc(num_cities, sizeof(struct City));
    if(c->list == NULL){
        free(c);
        exit(0);
    }
    c->total = num_cities;

    return c;
}

void Destroy_Cities(CityMap c){
    if(c == NULL) return;
    free(c->list);
    free(c);
}

/* Getters */
int City_Getx(CityMap c, int idx){ return c->list[idx].x; }
int City_Gety(CityMap c, int idx){ return c->list[idx].y; }
int City_GetNumber(CityMap c, int idx){ return c->list[idx].city_number; }
int City_GetCluster_root(CityMap c, int idx){ return c->list[idx].cluster_root; }
int City_Total(CityMap c){ return c->total; }

/* Inicialização em lote a partir do ficheiro .position */
void City_Read_FILE(FILE *position, CityMap c, int X_max, int Y_max, Cluster cl){
    /*
     *por segurança int cities do main não argumento pq teoricamente para 
     *a TAD é preciso que ela propria saiba o seu tamanho
     */
    int cities = c->total;
    int num, x, y;

    for(int i = 0; i < cities; i++){
        if(fscanf(position, "%d %d %d", &num, &x, &y) != 3) exit(0);
        if(num < 1 || num > cities || x <= 0 || x > X_max || y <= 0 || y > Y_max) exit(0);

        /* Garante que não há cidades duplicadas (calloc inicializou city_number a 0) */
        if(c->list[num - 1].city_number != 0) exit(0);

        c->list[num - 1].city_number = num;
        c->list[num - 1].x = x;
        c->list[num - 1].y = y;
        c->list[num - 1].cluster_root = Cluster_GetRoot(cl, num - 1);
    }
}
