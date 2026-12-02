/******************************************************************************
 * Nome:
 *   Files.c
 *
 * Descrição:
 *   Implementação da função de processamento de ficheiros 
 *
 ******************************************************************************/
#include <stdlib.h>
#include <string.h>
#include "Files.h"

/*
 *  Função:
 *    FileMan
 *
 *  Descrição:
 *    Confirma se os argumentos de entrada estão dentro do padrão
 *    e cria o ficheiro .results.
 *  Argumentos:
 *    Inteiro com o numero de argumentos:
 *    int argc
 *
 *    Array de string dos argumentos:
 *    char **argv
 *
 *    Tipo File que guarda o ficheiro .map:
 *    File **map
 *
 *    Tipo File que guarda o ficheiro .quests:
 *    File **quests
 *
 *    Tipo File que guarda o ficheiro .position:
 *    File **position
 *
 *    Char que guarda o nome do ficheiro .results:
 *    char *filenameResult
 *
 *    Guarda o nome do primeiro argumento 1 de argv
 *  Valor que retorna:
 *    Nada.
 */
void FileMan(int argc, char **argv, FILE **map, FILE **quests, FILE **position, char *filenameResult){
    //verificação do numero de argumentos corretos
    if(argc!=4) exit(0);
    //verificação do tipo de ficheiros corretos
    int j = strlen(argv[1]);
    if( j < 8) exit(0);
    char *temp_;
    temp_ = &argv[1][j-7];
    if (strcmp(temp_, ".quests") == 0){
        *quests = fopen(argv[1], "r");
        argv[1][j - 7] = '\0';
        sprintf(filenameResult, "%s.results", argv[1]);
        argv[1][j - 7] = '.';     
        }
        else exit(0);
    j = strlen(argv[2]);
    if( j < 5) exit(0);
            temp_ = &argv[2][j-4];
            if (strcmp(temp_, ".map") == 0) *map = fopen(argv[2], "r");
            else exit(0);
    j = strlen(argv[3]);
    if( j < 10) exit(0);  
        temp_ = &argv[3][j-9];
        if( strcmp(temp_, ".position") == 0) *position = fopen(argv[3], "r");
        else exit(0);    
   
}
