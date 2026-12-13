#include <stdio.h>
#include <omp.h>

#define T 4

int main(void) {
    omp_lock_t lock;
    omp_init_lock(&lock);
    
    #pragma omp parallel num_threads(T)
    {
        int tid = omp_get_thread_num();
        for (int i = 0; i < 5; i++) {
            omp_set_lock(&lock);
            printf("Thread %d - starting locked region\n", tid);
            printf("Thread %d - ending locked region\n", tid);
            omp_unset_lock(&lock);
        }
    }

    omp_destroy_lock(&lock);
    return 0;
}