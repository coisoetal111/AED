#include <stdlib.h>
#include "Connect.h"

/* Struct do que constitui uma ligação */
struct Connect{
    double distance;
    int City_in;
    int City_out;
    int seen;
};

/* O contentor opaco que guarda o bloco contíguo de structs Connect e mais a capacidade de ligações (max edges) */
struct Connections{
    struct Connect *list;
    int total; //no fim é o numero de ligações efetivamente adicionadas nºcluster-1 tamanho max sempre
    int capacity;
};

/*
 *  Função:
 *    cmpConnect
 *
 *  Descrição:
 *    Função de comparação para o qsort de ligações. Ordena por City_in
 *    e, em caso de empate, por City_out.
 *
 *  Argumentos:
 *    Apontadores para as duas ligações a comparar:
 *    const void *x, const void *y
 *
 *  Valor que retorna:
 *    Negativo, zero ou positivo consoante x seja menor, igual ou maior que y.
 */
int cmpConnect(const void *x, const void *y){
  struct Connect *l = (struct Connect *)x;
  struct Connect *r = (struct Connect *)y;
  if (l->City_in != r->City_in) return l->City_in - r->City_in;
  return l->City_out - r->City_out;
}

/*
 *  Função:
 *    Create_Connections
 *
 *  Descrição:
 *    Construtor do TAD Connect. Aloca o contentor e espaço para
 *    max_edges ligações, inicialmente vazio. Termina o programa
 *    se a alocação falhar.
 *
 *  Argumentos:
 *    Número máximo de ligações:
 *    int max_edges
 *
 *  Valor que retorna:
 *    Connect alocado.
 */
Connect Create_Connections(int max_edges){
    Connect cn = (Connect) malloc(sizeof(struct Connections));
    if (cn == NULL) exit(0);

    cn->list = (struct Connect *) malloc(max_edges * sizeof(struct Connect));
    if (cn->list == NULL) {
        free(cn);
        exit(0);
    }
    cn->total = 0;
    cn->capacity = max_edges;
    return cn;
}

/*
 *  Função:
 *    Destroy_Connections
 *
 *  Descrição:
 *    Destruidor do TAD Connect. Liberta a lista de ligações e o contentor.
 *    Não faz nada se o apontador for NULL.
 *
 *  Argumentos:
 *    Connect a libertar:
 *    Connect cn
 *
 *  Valor que retorna:
 *    Nada.
 */
void Destroy_Connections(Connect cn){
    if (cn == NULL) return;
    free(cn->list);
    free(cn);
}

/*
 *  Função:
 *    Connect_Add
 *
 *  Descrição:
 *    Acrescenta uma ligação ao fim da lista, com a flag "seen" a 0.
 *    Termina o programa se a capacidade máxima já tiver sido atingida.
 *
 *  Argumentos:
 *    Connect cn
 *
 *    Cidades que a ligação une:
 *    int city_in, int city_out
 *
 *    Distância entre as duas cidades:
 *    double distance
 *
 *  Valor que retorna:
 *    Nada.
 */
void Connect_Add(Connect cn, int city_in, int city_out, double distance){
    if (cn == NULL || cn->total >= cn->capacity) exit(0);
    cn->list[cn->total].City_in = city_in;
    cn->list[cn->total].City_out = city_out;
    cn->list[cn->total].distance = distance;
    cn->list[cn->total].seen = 0;
    cn->total++;
}

/*
 *  Função:
 *    Connect_Sort
 *
 *  Descrição:
 *    Ordena as ligações por City_in e, em caso de empate, por City_out.
 *    Não faz nada se houver menos de duas ligações.
 *
 *  Argumentos:
 *    Connect cn
 *
 *  Valor que retorna:
 *    Nada.
 */
void Connect_Sort(Connect cn){
    if (cn == NULL || cn->total <= 1) return;
    qsort(cn->list, cn->total, sizeof(struct Connect), cmpConnect);
}

/*
 *  Função:
 *    ResetLigs
 *
 *  Descrição:
 *    Repõe a 0 a flag "seen" de todas as ligações, deixando-as
 *    todas como não percorridas.
 *
 *  Argumentos:
 *    Connect cn
 *
 *  Valor que retorna:
 *    Nada.
 */
void ResetLigs(Connect cn){
    if (cn == NULL) return;
    for (int i = 0; i < cn->total; i++) {
        cn->list[i].seen = 0;
    }
}

/*
 *  Função:
 *    Connect_Total
 *
 *  Descrição:
 *    Devolve o número de ligações efetivamente guardadas.
 *
 *  Argumentos:
 *    Connect cn
 *
 *  Valor que retorna:
 *    Inteiro com o número de ligações.
 */
int    Connect_Total(Connect cn){ return cn->total; }

/*
 *  Funções:
 *    Connect_GetIn, Connect_GetOut, Connect_GetDist, Connect_IsSeen
 *
 *  Descrição:
 *    Getters do TAD Connect. Devolvem, para a ligação de índice idx,
 *    respetivamente: City_in, City_out, a distância e a flag "seen".
 *
 *  Argumentos:
 *    Connect cn, int idx
 *
 *  Valor que retorna:
 *    Inteiro (ou double no caso da distância) com o valor pedido.
 */
int    Connect_GetIn(Connect cn, int idx){ return cn->list[idx].City_in; }
int    Connect_GetOut(Connect cn, int idx){ return cn->list[idx].City_out; }
double Connect_GetDist(Connect cn, int idx){ return cn->list[idx].distance; }
int    Connect_IsSeen(Connect cn, int idx){ return cn->list[idx].seen; }

/*
 *  Função:
 *    Connect_SetSeen
 *
 *  Descrição:
 *    Define a flag "seen" (1 = já percorrida, 0 = por percorrer) da
 *    ligação de índice idx. Termina o programa se o índice for inválido.
 *
 *  Argumentos:
 *    Connect cn
 *
 *    Índice da ligação:
 *    int idx
 *
 *    Novo valor da flag:
 *    int seen
 *
 *  Valor que retorna:
 *    Nada.
 */
void Connect_SetSeen(Connect cn, int idx, int seen){
    if (cn == NULL || idx < 0 || idx >= cn->total) exit(0);
    cn->list[idx].seen = seen;
}