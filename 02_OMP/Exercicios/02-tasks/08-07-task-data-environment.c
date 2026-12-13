#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define T 8

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Wrong arguments. Please use binary <amount_of_elements>\n");
        exit(1);
    }

    int tam = atoi(argv[1]);
    int current = 0;
    int retorno = 0;

    #pragma omp parallel num_threads(T) firstprivate(current) shared(retorno)
    {
        #pragma omp single nowait
        {
            printf("Thread %d executando a região single para tamanho %d\n", omp_get_thread_num(), tam);
            while (current < tam) {
                #pragma omp task firstprivate(current)
                {
                    printf("Thread %d executando a task %d\n", omp_get_thread_num(), current);
                    if (current % 2 == 0) {
                        #pragma omp critical(rc_retorno)
                        retorno++;
                    }
                }
                current++;
            }
        }
    }

    printf("Thread %d fora da região paralela; retorno %d\n", omp_get_thread_num(), retorno);
    return 0;
}
