#include <stdio.h>
#include <omp.h>

omp_nest_lock_t lock;

void Teste(int i) {
    int tid = omp_get_thread_num();
    omp_set_nest_lock(&lock);
    printf("Thread %d - starting nested locked region. i = %d\n", tid, i);
    printf("Thread %d - ending nested locked region. i = %d\n", tid, i);
    omp_unset_nest_lock(&lock);
}
int main(void) {
    #pragma omp parallel num_threads(4)
    {
        for (int i = 0; i < 5; i++) {
            omp_set_nest_lock(&lock);
            if (i % 3) Teste(i);
            omp_unset_nest_lock(&lock);
        }
    }

    omp_destroy_nest_lock(&lock);
}