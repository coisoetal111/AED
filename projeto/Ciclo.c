#include <stdlib.h>
#include <float.h>
#include <math.h>
#include "Ciclo.h"


//calcula a distância entre duas cidades
double dist(CityMap Cities, int idx_a, int idx_b){
    long long dx = (long long)City_Getx(Cities, idx_a) - City_Getx(Cities, idx_b);
    long long dy = (long long)City_Gety(Cities, idx_a) - City_Gety(Cities, idx_b);
    return sqrt((double)(dx * dx + dy * dy));
}

//atualiza um array com os valores guardados noutro array
void UpdateBestPath(int **inOut, double *distances, int **inOutA, double *distancesA, int iteration) {
  for(int i = 0; i < iteration; i++){
    inOut[i][0] = inOutA[i][0];
    inOut[i][1] = inOutA[i][1];
    distances[i] = distancesA[i];
  }
}

/*
* VERSÃO MODIFICADA DOS CAMINHOS DE HAMILTON
*
*   Percorre todas as possibilidades de caminho, e volta ao Source
*   Calcula as distâncias entre as cidades percorridas e guarda-as.
*   Implentado com uma bitmask e pruning se o caminho passar da melhor distância
*
*/
int Hamilton(int arestas, Connect ligs, CityMap Cities, int Source, int primeSource, double *bestD, double distance, int **inOut, double* distances, int **inOutA, double* distancesA, int iteration, int mask, int idx, int larg, double *nononoyoualreadyexist){
    double distA;
    if(distance >= *bestD) return 0; //Pruning, se a distância já for maior que a melhor

    /*
    *  PARTE CRUCIAL
    *  
    *  De modo a conseguir passar nos testes de performance temporal tivemos a necessidade de implementar
    * uma bitmask de modo a poder cortar ainda mais caminhos do que já cortavamos com simplesmente o bestD.
    * 
    * A int mask funciona como uma serie de interreptores, cada bit representa uma aresta da mst.
    * 
    * Um bit estar a 1 significa que aquela aresta já foi visitada.
    * 
    * Os bit menos significativo da int representa a ligação de índice 0 da estrutura de dados do tipo Connect e,
    * a partir daí as ligações estão ordenadas por ordem crescente (o bit á direita represente a ligação de índice 1 etc...).
    * 
    * Assim, se tivermos a mask ...(0)011, significa que as ligações 0 e 1 já foram percorridas. Temos
    * 2! = 2 maneiras de chegar a esta posição, o que significa que se uma destas situações tiver sido percorrida
    * numa distância inferior á outra, podemos cortar um caminho inteiro, pagando apenas o preço de calcular 2 arestas.
    * Com este exemplo deve ficar claro o quão a bitmask influência o tempo de execução do programa.
    * 
    * O idx responde á pregunta: Em que ponta da aresta estamos? idx's pares representam city_in e ímpares representam
    * city_out, logo idx=2*k para city_in e idx=2*k + 1 para city_out, para k = aresta em que estamos. Igualmente também podemos
    * determinar k a partir do idx, fazendo k=idx/2 para saber a que aresta pretence aquele idx. 
    * idx = 0 NÃO significa que estamos na cidade 0, o mesmo para qualquer outra cidade.
    * 
    * Mas onde é que se guardam as distâncias já percorridas?
    * 
    * No array de doubles nononoyoualreadyexist (nome escolhido em grupo). Não podemos guardar distâncias na
    * posição mask (nononoyoualreadyexist[mask]) pois também interessa a cidade em que estamos no momento (idx), mas também
    * não se pode guardar na posição mask+idx pois há varias combinações válidas destes dois números que dão o mesmo valor.
    * Acontece que a melhor maneira de garantir que cada situação tem o seu lugar no array e que ninguém perturba ninguém
    * ninguém é guardar a distância na posição mask*larg+idx. É daqui que vem a alta complexidade espacial deste algoritmo (2^arestas*2*arestas)
    * 
    * Fica aqui, deste modo, registado o nosso pedido de desculpas formal por usar algoritmos fora do que o professor lecionou
    * (apesar de nunca ter sido proíbido fica sempre aquele sentimento de culpa)
    * Ass. Diogo Pinto || Ass. Rodrigo Torres (P.S. O meu colega forçou me a assinar isto tenho medo deste codigo professor (eu nao fiz a task6) livreme disto no meu teste!! >_<)
    * ☆*: .｡. o(≧▽≦)o .｡.:*☆
    * 
    */
    if(nononoyoualreadyexist != NULL){//verificar se é NULL pois só se usa bitmask para arestas<18
    long long s = (long long)mask * larg + idx;
    if(distance >= nononoyoualreadyexist[s]) return 0;
    nononoyoualreadyexist[s] = distance;
    }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if(arestas == 0){ //já percorremos as arestas todas, agora é ir para casa que já se faz tarde
        if(Source != primeSource){//ainda temos de ir para casa
            distA = dist(Cities, Source - 1, primeSource - 1);
            if(distance + distA < *bestD){ 
                inOutA[iteration][0] = Source;//cidade onde nos encontramos
                inOutA[iteration][1] = primeSource;//casa
                distancesA[iteration] = distA;//distância que temos de percorrer para ir dormir
                UpdateBestPath(inOut, distances, inOutA, distancesA, iteration + 1);
                //marcar o fim do array
                inOut[iteration + 1][0] = -1;
                inOut[iteration + 1][1] = -1;
                distances[iteration + 1] = -1;
                *bestD = distance + distA;
                return 1;
            }
        }
        else if(distance < *bestD){//olha afinal já estamos em casa
            UpdateBestPath(inOut, distances, inOutA, distancesA, iteration);
            //marcar o fim do array
            inOut[iteration][0] = -1;
            inOut[iteration][1] = -1;
            distances[iteration] = -1;
            *bestD = distance;
            return 1;
        }
        return 0;//percorremos isto tudo e, no final, o caminho era pior. Acontece, paciência!!
    }
    
    int total_ligs = Connect_Total(ligs);
    for(int k = 0; k < total_ligs; k++){
        if(!Connect_IsSeen(ligs, k)){
            Connect_SetSeen(ligs, k, 1);

            int city_in  = Connect_GetIn(ligs, k);
            int city_out = Connect_GetOut(ligs, k);
            double city_dist = Connect_GetDist(ligs, k);
            
            if(Source != city_out && Source != city_in){//caso mais chato, temos de verificar 2 situações
                //escolhida a aresta, escolhemos percorrê-la no sentido city_in->city_out
                inOutA[iteration][0] = Source;
                inOutA[iteration][1] = city_out;
                distancesA[iteration] = dist(Cities, Source - 1, city_out - 1);
                inOutA[iteration + 1][0] = city_out;
                inOutA[iteration + 1][1] = city_in;
                distancesA[iteration + 1] = city_dist;
                Hamilton(arestas - 1, ligs, Cities, city_in, primeSource, bestD, distance + distancesA[iteration], inOut, distances, inOutA, distancesA, iteration + 2, mask | (1 << k), 2*k, larg, nononoyoualreadyexist);
                
                //escolhida a aresta, escolhemos percorrê-la no sentido city_out->city_in
                inOutA[iteration][1] = city_in;
                distancesA[iteration] = dist(Cities, Source - 1, city_in - 1);
                inOutA[iteration + 1][0] = city_in;
                inOutA[iteration + 1][1] = city_out;
                distancesA[iteration + 1] = city_dist;
                Hamilton(arestas - 1, ligs, Cities, city_out, primeSource, bestD, distance + distancesA[iteration], inOut, distances, inOutA, distancesA, iteration + 2, mask | (1 << k), 2*k + 1, larg, nononoyoualreadyexist);
            
            //Se já estamos numa das pontas de uma aresta mais vale percorrê-la, não vale a pena ir para a outra ponta.
            }else if(Source == city_out && Source != city_in){
                inOutA[iteration][0] = city_out;
                inOutA[iteration][1] = city_in;
                distancesA[iteration] = city_dist;
                Hamilton(arestas - 1, ligs, Cities, city_in, primeSource, bestD, distance, inOut, distances, inOutA, distancesA, iteration + 1, mask | (1 << k), 2*k, larg, nononoyoualreadyexist);
                // Fzr a opção de ir á City_in nunca dá um resultado melhor logo não é necessário fazê-lo
            }else if(Source != city_out && Source == city_in){
                // Fzr a opção de ir á City_out nunca dá um resultado melhor logo não é necessário fazê-lo    
                inOutA[iteration][0] = city_in;
                inOutA[iteration][1] = city_out;
                distancesA[iteration] = city_dist;
                Hamilton(arestas - 1, ligs, Cities, city_out, primeSource, bestD, distance, inOut, distances, inOutA, distancesA, iteration + 1, mask | (1 << k), 2*k + 1, larg, nononoyoualreadyexist);
            }else{
                exit(0);//não é suposto o pc correr esta linha
            }
            Connect_SetSeen(ligs, k, 0);
        }
    } 
    return 0;
}


//Calcula um ciclo "bom" apenas por ir atrás da cidade mais próxima
double GreedyPath(Connect ligs, int Source, int primeSource, CityMap Cities, double distance, int **inOut, double* distances, int iteration) {
    int total_ligs = Connect_Total(ligs);
    int all_seen = 1;
    int i;
    for (i = 0; i < total_ligs; i++){
        if (Connect_IsSeen(ligs, i) == 0){
            all_seen = 0;
            break;
        }
    }


    if (all_seen) {// já acabou, voltamos ao inicio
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
        ResetLigs(ligs);//meter todas as flags seen = 0
        return distance;
    }

    int out = -1, inBetween = -1;
    double h, bestD = DBL_MAX;


    //que cidade ainda por visitar está mais perto da cidade em que estamos?
    for (int k = 0; k < total_ligs; k++) {
        int city_in  = Connect_GetIn(ligs, k);
        int city_out = Connect_GetOut(ligs, k);
        int seen  = Connect_IsSeen(ligs, k);

        
        h = dist(Cities, Source - 1, city_in - 1);
        
        if (h < bestD && seen == 0) {
            bestD = h;
            out = k;
            inBetween = city_in;
        }

        
        h = dist(Cities, Source - 1, city_out - 1);
        if (h < bestD && seen == 0) {
            bestD = h;
            out = k;
            inBetween = city_out;
        }
    }
    /*
    * Agora dependendo da cidade mais perto (in ou out) determinamos a distância á outra ponta
    * O caminho portanto fica Source->inBetween->nextSource
    */
    Connect_SetSeen(ligs, out, 1);
    int out_in  = Connect_GetIn(ligs, out);
    int out_out = Connect_GetOut(ligs, out);
    int nextSource = (inBetween == out_out) ? out_in : out_out;

    //Como pode acontecer que Source = inBetween acrescentamos este if, para o caso contrário
    if (Source != inBetween) {
        inOut[iteration][0] = Source;
        inOut[iteration][1] = inBetween;
        distances[iteration] = bestD; // distância extra. só acontece se Source != inBetween.
        iteration++;
    }

    inOut[iteration][0] = inBetween;
    inOut[iteration][1] = nextSource;
    distances[iteration] = Connect_GetDist(ligs, out);

    
    //Repete-se o mesmo trabalho mas o source da próxima iteração é o nextSource desta
    return GreedyPath(ligs, nextSource, primeSource, Cities, distance + bestD, inOut, distances, iteration + 1);
}