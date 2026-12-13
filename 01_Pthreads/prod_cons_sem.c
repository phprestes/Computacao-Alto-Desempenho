#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_PRODUCED 200
#define MAX_QUEUE 7
#define NUM_PRODUCER 2
#define NUM_CONSUMER 2

sem_t mutex, empty, full;
int queue[MAX_QUEUE], produced = 0, consumed = 0;
int in = 0, out = 0;

void *producer(void) {
    int item, stay = 1;

    do {
        sem_wait(&empty);
        sem_wait(&mutex);

        if (produced < MAX_PRODUCED) {
            item = rand() % 1000;
            queue[in] = item;
            produced++;
            printf("[Produtor] Item %d gerado (valor: %d) na posicao %d\n", produced, item, in);
            in = (in + 1) % MAX_QUEUE;
        } else {
            stay = 0;
        }
        
        sem_post(&mutex);
        sem_post(&full);
    } while (stay);

    printf("Thread produtora saindo\n");
    pthread_exit(0);
}

void *consumer(void) {
    int item, stay = 1, local_out, local_consumed;

    do {
        sem_wait(&full);
        sem_wait(&mutex);

        if (consumed < MAX_PRODUCED) {
            item = queue[out];
            local_out = out;
            out = (out + 1) % MAX_QUEUE;
            consumed++;
            local_consumed = consumed;
        } else {
            stay = 0;
        }

        sem_post(&empty);
        sem_post(&mutex);

        if (stay) printf("[Consumidor] Item %d retirado (valor: %d) da posicao %d\n", local_consumed, item, local_out);
    } while (stay);

    sem_post(&full);
    printf("Thread consumidora saindo\n");
    pthread_exit(0);
}


int main(void) {
    pthread_t producers_handles[NUM_PRODUCER];
    pthread_t consumers_handles[NUM_CONSUMER];

    sem_init(&mutex, 0 , 1);
	sem_init(&empty, 0, MAX_QUEUE);
	sem_init(&full, 0, 0);

    for (int i = 0; i < NUM_PRODUCER; i++) {
        if (pthread_create(&producers_handles[i], NULL, (void *) producer, NULL) != 0) {
            printf("Erro ao criar a thread produtora %d! Saindo!\n", i);
            exit(1);
        }
    }

    for (int i = 0; i < NUM_CONSUMER; i++) {
        if (pthread_create(&consumers_handles[i], NULL, (void *) consumer, NULL) != 0) {
            printf("Erro ao criar a thread consumidora %d! Saindo!\n", i);
            exit(1);
        }
    }

    for (int i = 0; i < NUM_PRODUCER; i++) {
        pthread_join(producers_handles[i], NULL);
    }

    for (int i = 0; i < NUM_CONSUMER; i++) {
        pthread_join(consumers_handles[i], NULL);
    }

    sem_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    printf("Thread pai saindo.\n");
    exit(0);
}