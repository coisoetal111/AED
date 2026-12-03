#include <stdlib.h>
#include <float.h>
#include "Ciclo.h"

void UpdateBestPath(int **inOut, double *distances, int **inOutA, double *distancesA, int iteration) {
  for (int i = 0; i < iteration; i++) {
    inOut[i][0] = inOutA[i][0];
    inOut[i][1] = inOutA[i][1];
    distances[i] = distancesA[i];
  }
}

int Hamilton(int arestas, Connect *ligs, City *Cities, int Source, int primeSource, double *bestD, int cities, double distance, int **inOut, double* distances, int **inOutA, double* distancesA, int iteration, int **memo6) {
    
    double distA;
    if(distance >= *bestD) return 0;
    if(arestas == 0) {
        if (Source != primeSource) {
            distA = dist(&Cities[Source - 1], &Cities[primeSource - 1]);
            if (distance + distA < *bestD){
                inOutA[iteration][0] = Source;
                inOutA[iteration][1] = primeSource;
                distancesA[iteration] = distA;
                UpdateBestPath(inOut, distances, inOutA, distancesA, iteration + 1);
                inOut[iteration + 1][0] = -1;
                inOut[iteration + 1][1] = -1;
                distances[iteration + 1] = -1;
                *bestD = distance + distA;
                return 1;
            }
        }
        else if (distance < *bestD){
            UpdateBestPath(inOut, distances, inOutA, distancesA, iteration);
            inOut[iteration][0] = -1;
            inOut[iteration][1] = -1;
            distances[iteration] = -1;
            *bestD = distance;
            return 1;
        }
        return 0;
    }
    
    
    for (int k = 0; ligs[k].seen != -1; k++) if (!ligs[k].seen) {

        ligs[k].seen = 1;


        
        if(Source != ligs[k].City_out && Source != ligs[k].City_in){
            inOutA[iteration][0] = Source;
            inOutA[iteration][1] = ligs[k].City_out;
            distancesA[iteration] = dist(&Cities[Source - 1], &Cities[ligs[k].City_out - 1]);
            inOutA[iteration + 1][0] = ligs[k].City_out;
            inOutA[iteration + 1][1] = ligs[k].City_in;
            distancesA[iteration + 1] = ligs[k].distance;
            Hamilton(arestas - 1, ligs, Cities, ligs[k].City_in, primeSource, bestD, cities, distance + distancesA[iteration], inOut, distances, inOutA, distancesA, iteration + 2, memo6);
            
            inOutA[iteration][1] = ligs[k].City_in;
            distancesA[iteration] = memo6[Source - 1][ligs[k].City_in - 1] != 0 ? memo6[Source - 1][ligs[k].City_in - 1] : dist(&Cities[Source - 1], &Cities[ligs[k].City_in - 1]);
            inOutA[iteration + 1][0] = ligs[k].City_in;
            inOutA[iteration + 1][1] = ligs[k].City_out;
            distancesA[iteration + 1] = ligs[k].distance;
            Hamilton(arestas - 1, ligs, Cities, ligs[k].City_out, primeSource, bestD, cities, distance + distancesA[iteration], inOut, distances, inOutA, distancesA, iteration + 2, memo6);
        }else if(Source == ligs[k].City_out && Source != ligs[k].City_in){
            inOutA[iteration][0] = ligs[k].City_out;
            inOutA[iteration][1] = ligs[k].City_in;
            distancesA[iteration] = ligs[k].distance;
            Hamilton(arestas - 1, ligs, Cities, ligs[k].City_in, primeSource, bestD, cities, distance, inOut, distances, inOutA, distancesA, iteration + 1, memo6);


            inOutA[iteration][1] = ligs[k].City_in;
            distancesA[iteration] = memo6[Source - 1][ligs[k].City_in - 1] != 0 ? memo6[Source - 1][ligs[k].City_in - 1] : dist(&Cities[Source - 1], &Cities[ligs[k].City_in - 1]);
            inOutA[iteration + 1][0] = ligs[k].City_in;
            inOutA[iteration + 1][1] = ligs[k].City_out;
            distancesA[iteration + 1] = ligs[k].distance;
            Hamilton(arestas - 1, ligs, Cities, ligs[k].City_out, primeSource, bestD, cities, distance + distancesA[iteration], inOut, distances, inOutA, distancesA, iteration + 2, memo6);
        }else if(Source != ligs[k].City_out && Source == ligs[k].City_in){
            inOutA[iteration][0] = Source;
            inOutA[iteration][1] = ligs[k].City_out;
            distancesA[iteration] = memo6[Source - 1][ligs[k].City_out - 1] != 0 ? memo6[Source - 1][ligs[k].City_out - 1] : dist(&Cities[Source - 1], &Cities[ligs[k].City_out - 1]);
            inOutA[iteration + 1][0] = ligs[k].City_out;
            inOutA[iteration + 1][1] = ligs[k].City_in;
            distancesA[iteration + 1] = ligs[k].distance;
            Hamilton(arestas - 1, ligs, Cities, ligs[k].City_in, primeSource, bestD, cities, distance + distancesA[iteration], inOut, distances, inOutA, distancesA, iteration + 2, memo6);

            inOutA[iteration][0] = ligs[k].City_in;
            inOutA[iteration ][1] = ligs[k].City_out;
            distancesA[iteration] = ligs[k].distance;
            Hamilton(arestas - 1, ligs, Cities, ligs[k].City_out, primeSource, bestD, cities, distance, inOut, distances, inOutA, distancesA, iteration + 1, memo6);
        } else exit(0);
        

        ligs[k].seen = 0;
    }
    
    return 0;
}

double GreedyPath(Connect *ligs, int Source, int primeSource, City *Cities, int cities, double distance, int **inOut, double* distances, int iteration, int **memo6) {

    int i;
    for(i = 0; ligs[i].seen != -1; i++) if(ligs[i].seen == 0) break;
    if(ligs[i].seen == -1) {
        if (primeSource != Source) {
        double d = dist(&Cities[Source - 1], &Cities[primeSource - 1]);
        inOut[iteration][0] = Source;
        inOut[iteration][1] = primeSource;
        distances[iteration] = d;
        iteration++;
        distance += d;
    }
    inOut[iteration][0] = -1;
    inOut[iteration][1] = -1;
    distances[iteration] = -1;
    ResetLigs(ligs);
    return distance;
    }

    int out = -1, inBetween = -1, k = 0;
    double h, bestD = DBL_MAX;
    for(k = 0; ligs[k].seen != -1; k++){
        if(memo6[Source - 1][ligs[k].City_in - 1] != 0) h = memo6[Source - 1][ligs[k].City_in - 1];
        else {
            h = dist(&Cities[Source - 1], &Cities[ligs[k].City_in - 1]);
            memo6[Source - 1][ligs[k].City_in - 1] = h;
            memo6[ligs[k].City_in - 1][Source - 1] = h;
        }
        if(h < bestD && ligs[k].seen == 0) {
            bestD = h;
            out = k;
            inBetween = ligs[k].City_in;
        }
        if(memo6[Source - 1][ligs[k].City_out - 1] != 0) h = memo6[Source - 1][ligs[k].City_out - 1];
        else {
            h = dist(&Cities[Source - 1], &Cities[ligs[k].City_out - 1]);
            memo6[Source - 1][ligs[k].City_out - 1] = h;
            memo6[ligs[k].City_out - 1][Source - 1] = h;
        }
        if((h = dist(&Cities[Source - 1], &Cities[ligs[k].City_out - 1])) < bestD && ligs[k].seen == 0) {
            bestD = h;
            out = k;
            inBetween = ligs[k].City_out;
        }
    }

    ligs[out].seen = 1;
    int nextSource = inBetween == ligs[out].City_out ? ligs[out].City_in : ligs[out].City_out;
    

    if (Source != inBetween) {
        inOut[iteration][0] = Source;
        inOut[iteration][1] = inBetween;
        distances[iteration] = bestD;
        iteration++;
    }
    
    inOut[iteration][0] = inBetween;
    inOut[iteration][1] = nextSource;
    distances[iteration] = dist(&Cities[inBetween - 1], &Cities[nextSource - 1]);
    iteration++;
    

    return GreedyPath(ligs, nextSource, primeSource, Cities, cities, distance + bestD, inOut, distances, iteration, memo6);

    
}