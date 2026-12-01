#include <stdlib.h>
#include "Cluster.h"

void WCQU(int operations, FILE* map, int* clusters, int cities){
    
    if(operations == 0){
        for (int i = 0; i < cities; i++) clusters[i] = i + 1; 
        return;
    }

    int i, j, p, q, t, x, k = 0;
    int *size = (int *) malloc(cities * sizeof(int));
    if (size == NULL) exit(0);
  
    for (i = 0; i < cities; i++) {
        clusters[i] = i + 1;
        size[i] = 1;
    }
   
    while (k < operations && fscanf(map, " %d %d", &p, &q) == 2) {
        k++;
        if(p < 1 || p > cities || q < 1 || q > cities) exit(0);
         for (i = p; i != clusters[i - 1]; i = clusters[i - 1]); 
        for (j = q; j != clusters[j - 1]; j = clusters[j - 1]);
        if (i == j) {
            continue;
        }
        if (size[i -1] < size[j - 1]) {
            clusters[i - 1] = j;
            size[j - 1] += size[i - 1];
            t = j;
        }
        else {
            clusters[j - 1] = i;
            size[i - 1] += size[j - 1];
            t = i;
        }
      
        for (i = p; i != clusters[i - 1]; i = x) {
            x = clusters[i - 1];
            clusters[i - 1] = t;
        }
        for (j = q; j != clusters[j - 1]; j = x) {   
            x = clusters[j - 1];
            clusters[j - 1] = t;
        }
    }


    for(int k = 1; k <= cities; k++){
        int root = k;
        while(root != clusters[root - 1]) root = clusters[root - 1];
        clusters[k - 1] = root;
    }
    free(size);
    return;
}

int cmpSorted(const void *x, const void *y) {
    SortedCity *c1 = (SortedCity *)x;
    SortedCity *c2 = (SortedCity *)y;
    
    if (c1->cluster_root == c2->cluster_root) {
        return (c1->city_number - c2->city_number);
    }
    
    return (c1->cluster_root - c2->cluster_root);
}

void SortedCityMan(SortedCity *SortedCities, int cities, int* clusters){
    for(int i = 0; i < cities; i++){
        SortedCities[i].city_number = i + 1;
        SortedCities[i].cluster_root = clusters[i];
    }
  
    int first = 0, last, i;
    qsort(SortedCities, cities, sizeof(SortedCity), cmpSorted);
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
    qsort(SortedCities, cities, sizeof(SortedCity), cmpSorted);
    return;
}

int ClusterMan(int cities, SortedCity *SortedCities, int operations){

    if(operations == 0) return cities;

    int cluster_counter = 1, a = 0;
    for(int i = 1; i < cities; i++){
        if(SortedCities[i].cluster_root != SortedCities[a].cluster_root){
        cluster_counter++;
        a = i;
    }
    }
    
    
    return cluster_counter;
}