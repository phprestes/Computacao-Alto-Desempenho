#include <stdio.h>
#include <omp.h>

#define T 4

int main(void) {
    int tid, nthread, soma = 0;
    tid = omp_get_thread_num();
    nthread = omp_get_num_threads();
    printf("Hello-world da thread mestre  (região sequencial): %d. Num_threads=%d.\n", tid, nthread);

    #pragma omp parallel num_threads(T) private(tid, nthread) reduction(+: soma)
    {
        tid = omp_get_thread_num();
        nthread = omp_get_num_threads();
        soma = tid;
        printf("Hello-world da thread %d na região paralela, Num_threads aqui: %d\n", tid, nthread);
    }

    printf("Região sequencial: thread_num = %d, Num_threads = %d e soma=%d\n", tid, nthread, soma);
    return 0;
}