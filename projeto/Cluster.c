#include <stdlib.h>
#include "Cluster.h"

struct SortedCity{
    int city_number;
    int cluster_root;
};

struct ClusterSet{
    int *roots;
    struct SortedCity *sorted;
    int cities; //
    int total; //nº de clusters que ha
};

/* --- Funções auxiliares internas (ocultas com static) --- */

/*
 *  Função:
 *    cmpSorted
 *
 *  Descrição:
 *    Função de comparação para o qsort de SortedCity. Ordena por raiz
 *    do cluster e, em caso de empate, por número da cidade.
 *
 *  Argumentos:
 *    Apontadores para os dois elementos a comparar:
 *    const void *x, const void *y
 *
 *  Valor que retorna:
 *    Negativo, zero ou positivo consoante x seja menor, igual ou maior que y.
 */
int cmpSorted(const void *x, const void *y){
    struct SortedCity *c1 = (struct SortedCity *)x;
    struct SortedCity *c2 = (struct SortedCity *)y;
    if(c1->cluster_root == c2->cluster_root) {
        return (c1->city_number - c2->city_number);
    }
    return (c1->cluster_root - c2->cluster_root);
}


/*
 *  Função:
 *    WCQU
 *
 *  Descrição:
 *    Weighted Quick-Union com compressão de caminhos. Lê do ficheiro .map
 *    as ligações entre cidades e junta os respetivos clusters (o mais pequeno
 *    é ligado ao maior). No fim, cada posição do array fica com a raiz
 *    do cluster da cidade correspondente. Se não houver operações cada cidade
 *    é a sua própria raiz. Termina o programa se alguma cidade for inválida
 *    ou se o ficheiro tiver menos ligações do que o indicado.
 *
 *  Argumentos:
 *    Número de ligações a ler:
 *    int operations
 *
 *    Tipo File que guarda o ficheiro .map:
 *    FILE *map
 *
 *    Array onde se guardam as raízes (clusters[i] = raiz da cidade i+1):
 *    int *clusters
 *
 *    Número de cidades:
 *    int cities
 *
 *  Valor que retorna:
 *    Nada.
 */
void WCQU(int operations, FILE *map, int *clusters, int cities){
    if(operations == 0){
        for (int i = 0; i < cities; i++) clusters[i] = i + 1;
        return;
    }

    int i, j, p, q, t, x, k = 0;
    int *size = (int *) malloc(cities * sizeof(int));
    if(size == NULL) exit(0);

    for(i = 0; i < cities; i++){
        clusters[i] = i + 1;
        size[i] = 1;
    }

    while(k < operations && fscanf(map, " %d %d", &p, &q) == 2){
        k++;
        if(p < 1 || p > cities || q < 1 || q > cities) exit(0);
        for(i = p; i != clusters[i - 1]; i = clusters[i - 1]);
        for(j = q; j != clusters[j - 1]; j = clusters[j - 1]);
        if(i == j) continue;

        if(size[i - 1] < size[j - 1]){
            clusters[i - 1] = j;
            size[j - 1] += size[i - 1];
            t = j;
        }else{
            clusters[j - 1] = i;
            size[i - 1] += size[j - 1];
            t = i;
        }

        for(i = p; i != clusters[i - 1]; i = x){
            x = clusters[i - 1];
            clusters[i - 1] = t;
        }
        for(j = q; j != clusters[j - 1]; j = x){
            x = clusters[j - 1];
            clusters[j - 1] = t;
        }
    }
    if(k != operations) exit(0);

    for(int c = 1; c <= cities; c++){
        int root = c;
        while (root != clusters[root - 1]) root = clusters[root - 1];
        clusters[c - 1] = root;
    }
    free(size);
}


/*
 *  Função:
 *    SortedCityMan
 *
 *  Descrição:
 *    Cria o array de cidades ordenado por cluster. Ordena as cidades,
 *    atribui a cada cluster como identificador o menor número de cidade
 *    que lhe pertence e volta a ordenar, ficando os clusters por ordem
 *    crescente do seu identificador e as cidades por ordem crescente
 *    dentro de cada cluster.
 *
 *  Argumentos:
 *    Array a preencher com as cidades ordenadas:
 *    struct SortedCity *SortedCities
 *
 *    Número de cidades:
 *    int cities
 *
 *    Array com as raízes de cada cidade:
 *    const int *clusters
 *
 *  Valor que retorna:
 *    Nada.
 */
void SortedCityMan(struct SortedCity *SortedCities, int cities, const int *clusters){
    for(int i = 0; i < cities; i++){
        SortedCities[i].city_number = i + 1;
        SortedCities[i].cluster_root = clusters[i];
    }

    int first = 0, last, i;
    qsort(SortedCities, cities, sizeof(struct SortedCity), cmpSorted);
    for(i = 0; i < cities; i++){
        if(i == 0) first = i;
        if(SortedCities[i].cluster_root != SortedCities[first].cluster_root){
            last = i - 1;
            for(int j = first; j <= last; j++){
                SortedCities[j].cluster_root = SortedCities[first].city_number;
            }
            first = i;
        }
    }

    last = cities - 1;
    for(int j = first; j <= last; j++){
        SortedCities[j].cluster_root = SortedCities[first].city_number;
    }
    qsort(SortedCities, cities, sizeof(struct SortedCity), cmpSorted);
}


/*
 *  Função:
 *    ClusterMan
 *
 *  Descrição:
 *    Conta o número de clusters existentes percorrendo o array ordenado
 *    e contando as mudanças de raiz. Se não houve operações, cada cidade
 *    é um cluster.
 *
 *  Argumentos:
 *    Número de cidades:
 *    int cities
 *
 *    Array de cidades ordenadas por cluster:
 *    const struct SortedCity *SortedCities
 *
 *    Número de operações lidas do ficheiro .map:
 *    int operations
 *
 *  Valor que retorna:
 *    Inteiro com o número de clusters.
 */
int ClusterMan(int cities, const struct SortedCity *SortedCities, int operations){
    if(operations == 0) return cities;

    int cluster_counter = 1, a = 0;
    for (int i = 1; i < cities; i++){
        if (SortedCities[i].cluster_root != SortedCities[a].cluster_root){
            cluster_counter++;
            a = i;
        }
    }
    return cluster_counter;
}

/* --- Interface Pública do TAD --- */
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
Cluster Create_Clusters(int cities){
    Cluster cl = (Cluster) malloc(sizeof(struct ClusterSet));
    if(cl == NULL) exit(0);

    cl->roots = (int *) malloc(cities * sizeof(int));
    cl->sorted = (struct SortedCity *) malloc(cities * sizeof(struct SortedCity));
    if(cl->roots == NULL || cl->sorted == NULL){
        free(cl->roots);
        free(cl->sorted);
        free(cl);
        exit(0);
    }
    cl->cities = cities;
    cl->total = cities;
    return cl;
}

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
void Destroy_Clusters(Cluster cl){
    if(cl == NULL) return;
    free(cl->roots);
    free(cl->sorted);
    free(cl);
}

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
void Cluster_Build(Cluster cl, FILE *map, int operations){
    if(cl == NULL || map == NULL) exit(0);

    WCQU(operations, map, cl->roots, cl->cities);
    SortedCityMan(cl->sorted, cl->cities, cl->roots);
    cl->total = ClusterMan(cl->cities, cl->sorted, operations);
}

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
int Cluster_Total(Cluster cl){ return cl->total; }
int Cluster_TotalCities(Cluster cl){ return cl->cities; }

/*
 *  Função:
 *    Cluster_GetRoot
 *
 *  Descrição:
 *    Devolve a raiz do cluster da cidade na posição idx
 *    (número da cidade - 1).
 *
 *  Argumentos:
 *    Cluster cl, int idx
 *
 *  Valor que retorna:
 *    Inteiro com a raiz do cluster.
 */
int Cluster_GetRoot(Cluster cl, int idx){ return cl->roots[idx]; }

/*
 *  Funções:
 *    Cluster_GetSortedCityNumber, Cluster_GetSortedClusterRoot
 *
 *  Descrição:
 *    Devolvem, para a posição idx do array ordenado por cluster,
 *    o número da cidade e o identificador do seu cluster, respetivamente.
 *
 *  Argumentos:
 *    Cluster cl, int idx
 *
 *  Valor que retorna:
 *    Inteiro com o valor pedido.
 */
int Cluster_GetSortedCityNumber(Cluster cl, int idx){ return cl->sorted[idx].city_number; }
int Cluster_GetSortedClusterRoot(Cluster cl, int idx){ return cl->sorted[idx].cluster_root; }
