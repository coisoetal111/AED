#ifndef CONNECT_H
#define CONNECT_H

typedef struct {
    double distance;
    int City_in;
    int City_out;
    int seen;
} Connect;

int  cmpConnect(const void *x, const void *y);
void ResetLigs(Connect *ligs);

#endif