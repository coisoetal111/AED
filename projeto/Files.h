/******************************************************************************
 * Nome:
 *   Files.h
 *
 * Descrição:
 *   Header file para a função de processamento de ficheiros 
 *
 ******************************************************************************/
#ifndef FILES_H
#define FILES_H
#include <stdio.h>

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
void FileMan(int argc, char **argv, FILE **map, FILE **quests, FILE **position, char *filenameResult);

#endif
