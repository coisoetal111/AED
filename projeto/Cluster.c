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

int cmpSorted(const void *x, const void *y){
    struct SortedCity *c1 = (struct SortedCity *)x;
    struct SortedCity *c2 = (struct SortedCity *)y;
    if(c1->cluster_root == c2->cluster_root) {
        return (c1->city_number - c2->city_number);
    }
    return (c1->cluster_root - c2->cluster_root);
}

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

void Destroy_Clusters(Cluster cl){
    if(cl == NULL) return;
    free(cl->roots);
    free(cl->sorted);
    free(cl);
}

void Cluster_Build(Cluster cl, FILE *map, int operations){
    if(cl == NULL || map == NULL) exit(0);

    WCQU(operations, map, cl->roots, cl->cities);
    SortedCityMan(cl->sorted, cl->cities, cl->roots);
    cl->total = ClusterMan(cl->cities, cl->sorted, operations);
}

int Cluster_Total(Cluster cl){ return cl->total; }
int Cluster_GetRoot(Cluster cl, int idx){ return cl->roots[idx]; }
int Cluster_GetSortedCityNumber(Cluster cl, int idx){ return cl->sorted[idx].city_number; }
int Cluster_GetSortedClusterRoot(Cluster cl, int idx){ return cl->sorted[idx].cluster_root; }
int Cluster_TotalCities(Cluster cl){ return cl->cities; }