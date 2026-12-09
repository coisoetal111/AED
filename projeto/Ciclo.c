#include <stdlib.h>
#include <float.h>
#include <math.h>
#include "Ciclo.h"

double dist(CityMap Cities, int idx_a, int idx_b){
    long long dx = (long long)City_Getx(Cities, idx_a) - City_Getx(Cities, idx_b);
    long long dy = (long long)City_Gety(Cities, idx_a) - City_Gety(Cities, idx_b);
    return sqrt((double)(dx * dx + dy * dy));
}

void UpdateBestPath(int **inOut, double *distances, int **inOutA, double *distancesA, int iteration) {
  for(int i = 0; i < iteration; i++){
    inOut[i][0] = inOutA[i][0];
    inOut[i][1] = inOutA[i][1];
    distances[i] = distancesA[i];
  }
}

int Hamilton(int arestas, Connect ligs, CityMap Cities, int Source, int primeSource, double *bestD, double distance, int **inOut, double* distances, int **inOutA, double* distancesA, int iteration, double **memo6){
    double distA;
    if(distance >= *bestD) return 0;


    if(arestas == 0){
        if(Source != primeSource){
            distA = dist(Cities, Source - 1, primeSource - 1);
            if(distance + distA < *bestD){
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
        else if(distance < *bestD){
            UpdateBestPath(inOut, distances, inOutA, distancesA, iteration);
            inOut[iteration][0] = -1;
            inOut[iteration][1] = -1;
            distances[iteration] = -1;
            *bestD = distance;
            return 1;
        }
        return 0;
    }
    
    int total_ligs = Connect_Total(ligs);
    for(int k = 0; k < total_ligs; k++){
        if(!Connect_IsSeen(ligs, k)){
            Connect_SetSeen(ligs, k, 1);

            int city_in  = Connect_GetIn(ligs, k);
            int city_out = Connect_GetOut(ligs, k);
            double city_dist = Connect_GetDist(ligs, k);
            
            if(Source != city_out && Source != city_in){
                inOutA[iteration][0] = Source;
                inOutA[iteration][1] = city_out;
                distancesA[iteration] = dist(Cities, Source - 1, city_out - 1);
                inOutA[iteration + 1][0] = city_out;
                inOutA[iteration + 1][1] = city_in;
                distancesA[iteration + 1] = city_dist;
                Hamilton(arestas - 1, ligs, Cities, city_in, primeSource, bestD, distance + distancesA[iteration], inOut, distances, inOutA, distancesA, iteration + 2, memo6);
            
                inOutA[iteration][1] = city_in;
                distancesA[iteration] = (memo6[Source - 1][city_in - 1] != 0) ? memo6[Source - 1][city_in - 1] : dist(Cities, Source - 1, city_in - 1);
                inOutA[iteration + 1][0] = city_in;
                inOutA[iteration + 1][1] = city_out;
                distancesA[iteration + 1] = city_dist;
                Hamilton(arestas - 1, ligs, Cities, city_out, primeSource, bestD, distance + distancesA[iteration], inOut, distances, inOutA, distancesA, iteration + 2, memo6);
            }else if(Source == city_out && Source != city_in){
                inOutA[iteration][0] = city_out;
                inOutA[iteration][1] = city_in;
                distancesA[iteration] = city_dist;
                Hamilton(arestas - 1, ligs, Cities, city_in, primeSource, bestD, distance, inOut, distances, inOutA, distancesA, iteration + 1, memo6);
                // Fzr a opção de ir á City_in nunca dá um resultado melhor logo não é necessário fazê-lo
            }else if(Source != city_out && Source == city_in){
                // Fzr a opção de ir á City_out nunca dá um resultado melhor logo não é necessário fazê-lo    
                inOutA[iteration][0] = city_in;
                inOutA[iteration][1] = city_out;
                distancesA[iteration] = city_dist;
                Hamilton(arestas - 1, ligs, Cities, city_out, primeSource, bestD, distance, inOut, distances, inOutA, distancesA, iteration + 1, memo6);
            }else{
                exit(0);
            }
            Connect_SetSeen(ligs, k, 0);
        }
    } 
    return 0;
}

double GreedyPath(Connect ligs, int Source, int primeSource, CityMap Cities, double distance, int **inOut, double* distances, int iteration, double **memo6) {
    int total_ligs = Connect_Total(ligs);
    int all_seen = 1;
    int i;
    for (i = 0; i < total_ligs; i++){
        if (Connect_IsSeen(ligs, i) == 0){
            all_seen = 0;
            break;
        }
    }
    if (all_seen) {
        if (primeSource != Source) {
            double d = dist(Cities, Source - 1, primeSource - 1);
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

    int out = -1, inBetween = -1;
    double h, bestD = DBL_MAX;

    for (int k = 0; k < total_ligs; k++) {
        int city_in  = Connect_GetIn(ligs, k);
        int city_out = Connect_GetOut(ligs, k);
        int seen  = Connect_IsSeen(ligs, k);

        if (memo6[Source - 1][city_in - 1] != 0) {
            h = memo6[Source - 1][city_in - 1];
        } else {
            h = dist(Cities, Source - 1, city_in - 1);
            memo6[Source - 1][city_in - 1] = h;
            memo6[city_in - 1][Source - 1] = h;
        }
        if (h < bestD && seen == 0) {
            bestD = h;
            out = k;
            inBetween = city_in;
        }

        if (memo6[Source - 1][city_out - 1] != 0) {
            h = memo6[Source - 1][city_out - 1];
        } else {
            h = dist(Cities, Source - 1, city_out - 1);
            memo6[Source - 1][city_out - 1] = h;
            memo6[city_out - 1][Source - 1] = h;
        }
        if (h < bestD && seen == 0) {
            bestD = h;
            out = k;
            inBetween = city_out;
        }
    }

    Connect_SetSeen(ligs, out, 1);
    int out_in  = Connect_GetIn(ligs, out);
    int out_out = Connect_GetOut(ligs, out);
    int nextSource = (inBetween == out_out) ? out_in : out_out;

    if (Source != inBetween) {
        inOut[iteration][0] = Source;
        inOut[iteration][1] = inBetween;
        distances[iteration] = bestD;
        iteration++;
    }

    inOut[iteration][0] = inBetween;
    inOut[iteration][1] = nextSource;
    /*
     *sugestao usar Connect_GetDist(ligs, out); na linha 176 pq pelo que entendi do teu codigo esta a
     *calcular algo que ja sabiamos o valor por ser euclediano.
     */
    distances[iteration] = dist(Cities, inBetween - 1, nextSource - 1); 

    return GreedyPath(ligs, nextSource, primeSource, Cities, distance + bestD, inOut, distances, iteration, memo6);
}