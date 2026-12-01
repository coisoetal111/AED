#include <stdlib.h> 
#include <math.h>
#include "City.h"



double dist(const City *a, const City *b){
    long long dx = a->x - b->x;
    long long dy = a->y - b->y;
    return sqrt((double)(dx*dx + dy*dy));
}

void CityMan(FILE* map, City *Cities, int cities, int X_max, int Y_max, int* clusters){
    int num, x, y;
    for(int i = 0; i < cities; i++){
        if(fscanf(map, "%d %d %d", &num, &x, &y) != 3) exit(0);
        if(num < 1 || num > cities || x <= 0 || y <= 0 || x > X_max || y > Y_max) exit(0);
        Cities[i].city_number = num;
        Cities[i].x = x;
        Cities[i].y = y;
        Cities[i].cluster_root = clusters[i];
    }
    
    return;
}