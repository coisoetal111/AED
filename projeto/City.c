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
void Destroy_Cities(CityMap c){
    if(c == NULL) return;
    free(c->list);
    free(c);
}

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
int City_Getx(CityMap c, int idx){ return c->list[idx].x; }
int City_Gety(CityMap c, int idx){ return c->list[idx].y; }
int City_GetNumber(CityMap c, int idx){ return c->list[idx].city_number; }
int City_GetCluster_root(CityMap c, int idx){ return c->list[idx].cluster_root; }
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
int City_Total(CityMap c){ return c->total; }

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
