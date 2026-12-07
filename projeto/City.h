#ifndef CITY_H
#define CITY_H
#include <stdio.h>

typedef struct City Cities;
typedef struct {
    int x;
    int y;
    int city_number;
    int cluster_root;
} City;
/*Contrutor e destruidor*/
City Create_City(int x, int y, int city_number, int cluster_root);
void Destroy_City(City *c);

//setters e getters
int  City_Getx(City *c);
int  City_Gety(City *c);
int  City_Getnumber(City *c);
int  City_Getcluster_root(City *c);

void City_Setx(City *Cities, int x, int X_max);
void City_Sety(City *Cities, int y, int Y_max);
void City_Setnumber(City *Cities, int num);
void City_Setcluster_root(City *Cities, int *clusters);


//City man ja faz isso tudo dos sets
void   CityMan(FILE *position, City *Cities, int cities, int X_max, int Y_max, int *clusters);
double dist(const City *a, const City *b);


#endif
