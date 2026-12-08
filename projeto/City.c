#include <stdlib.h> 
#include <math.h>
#include "City.h"

struct City{
    int x;
    int y;
    int city_number;
    int cluster_root;
};

/*Contrutor e destruidor*/
City *Create_City(int x, int y, int city_number, int cluster_root){
    City *c = (City *) malloc(sizeof(City));
    if(c == NULL) exit(0);

    c->x = x;
    c->y= y;
    c->city_number = city_number;
    c->cluster_root = cluster_root;

    return c;
}
void Destroy_City(City *c){
    free(c);
}

//setters e getters
int  City_Getx(City *c){return c->x;}
int  City_Gety(City *c){return c->y;}
int  City_Getnumber(City *c){return c->city_number;}
int  City_Getcluster_root(City *c){return c->cluster_root;}

void City_Setx(City *Cities, int x, int X_max);
void City_Sety(City *Cities, int y, int Y_max);
void City_Setnumber(City *Cities, int num);
void City_Setcluster_root(City *Cities, int *clusters);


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
