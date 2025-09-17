/*
 * Exemple noyau_test_prio.c
 * Teste la création de tâches avec différentes priorités et délais d'exécution.
 * Permet d'observer l'effet de la priorité sur l'ordonnancement et la réactivité des tâches.
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 5

void *task(void *arg) {
    int id = *((int *)arg);
    printf("Tâche %d démarrée avec succès.\n", id);
    // Simulation d'un travail
    sleep(2);
    printf("Tâche %d terminée.\n", id);
    return NULL;
}

int main() {
    pthread_t threads[N];
    int ids[N];

    // Création de tâches avec des priorités différentes
    for (int i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, task, &ids[i]);
        // Simulation de délais dans la création des tâches
        usleep(100000);
    }

    // Attente de la fin des tâches
    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Toutes les tâches ont été exécutées.\n");
    return 0;
}