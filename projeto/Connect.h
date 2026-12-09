#ifndef CONNECT_H
#define CONNECT_H

typedef struct Connections *Connect;

/* Construtor e Destruidor */
Connect Create_Connections(int max_edges);
void Destroy_Connections(Connect cn);

/* Operações de inserção, ordenação e reinicialização */
void Connect_Add(Connect cn, int city_in, int city_out, double distance);
void Connect_Sort(Connect cn);
void ResetLigs(Connect cn);

/* Getters e Setters */
int Connect_Total(Connect cn);
int Connect_GetIn(Connect cn, int idx);
int Connect_GetOut(Connect cn, int idx);
double Connect_GetDist(Connect cn, int idx);
int Connect_IsSeen(Connect cn, int idx);
void Connect_SetSeen(Connect cn, int idx, int seen);

#endif