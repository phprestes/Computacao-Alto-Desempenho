#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdint.h>

#define QTD 7

sem_t sem[QTD];
pthread_t t[QTD];
int tkn = 0;

void *token(void *arg) {
    int id = (intptr_t) arg;
    if (id == 0) {
        for (int i = 1; i < QTD; i++) {
            sem_init(&sem[i], 0, 0);
        }

        for (int i = 1; i < QTD; i++) {
            if (pthread_create(&t[i], NULL, (void *) token, (void *)(intptr_t) i) != 0) {
                printf("Erro ao criar a thread %d! Saindo!\n", i);
                exit(1);
            }
        }
    }

    sem_wait(&sem[id]);
    printf("Sou o %d com o token: %d e vou ativar o %d\n", id, ++tkn, (id+1) % QTD);
    sem_post(&sem[(id+1) % QTD]);

    if (id == 0) {
        sem_wait(&sem[0]);

        for (int i = 1; i < QTD; i++) {
            pthread_join(t[i], NULL);
            printf("Nó %d saindo!\n", i);
            sem_destroy(&sem[i]);
        }

        sem_destroy(&sem[0]);
    }
}

int main(void) {
    sem_init(&sem[0], 0, 1);

    if (pthread_create(&t[0], NULL, (void *) token, 0) != 0) { 
        printf("Erro ao criar a thread 0! Saindo!\n");
        exit(1);
    }

    pthread_join(t[0], NULL);
    printf("Nó %d saindo!\n", 0);

    printf("Encerrando...\n");
    return 0;
}