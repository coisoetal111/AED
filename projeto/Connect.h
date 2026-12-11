#ifndef CONNECT_H
#define CONNECT_H

/* Ponteiro opaco para o conjunto de arestas */
typedef struct Connections *Connect;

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
Connect Create_Connections(int max_edges);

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
void Destroy_Connections(Connect cn);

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
void Connect_Add(Connect cn, int city_in, int city_out, double distance);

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
void Connect_Sort(Connect cn);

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
void ResetLigs(Connect cn);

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
int Connect_Total(Connect cn);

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
int Connect_GetIn(Connect cn, int idx);
int Connect_GetOut(Connect cn, int idx);
double Connect_GetDist(Connect cn, int idx);
int Connect_IsSeen(Connect cn, int idx);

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
void Connect_SetSeen(Connect cn, int idx, int seen);

#endif