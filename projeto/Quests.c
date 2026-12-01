#include "tasks.h"
#include "Quests.h"

void QuestsMan(FILE* results, FILE* quests, SortedCity *SortedCities, int cluster_counter, int cities, int* clusters, City *Cities, Connect *ligs, int *memo4){
    int h, quest = 0, arestas = 0, Source = 0;
    while ((fscanf(quests, " Task%d", &quest) == 1)){
        switch (quest){
            case 1:
                Task1(cluster_counter, results);
                break;
            case 2:
                 Task2(SortedCities, cluster_counter, cities, results);
                 break;
            case 3:
                Task3(quests, Cities, cities, clusters, results, cluster_counter);
                break;
            case 4:
                Task4(quests, Cities, cities, clusters, results, cluster_counter, memo4);
                break;
            case 5:
                arestas = Task5(Cities, cities, clusters, cluster_counter, results, ligs);
                break;
            case 6:
                if((fscanf(quests, " %d", &Source) == 1) && arestas > 0 && Source >= 1 && Source <= cities)
                    Task6(results, Source, ligs, Cities, cities, arestas);
                else fprintf(results, "Task6 %d -2\n\n", Source);
                break;
        }
         while((h = fgetc(quests)) != '\n' && h != EOF);
    }
    return;
}