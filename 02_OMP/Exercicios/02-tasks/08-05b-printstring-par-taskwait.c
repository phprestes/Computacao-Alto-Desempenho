#include <stdio.h>
#include <omp.h>

int main(void) {
    #pragma omp parallel num_threads(2)
    {
        #pragma omp single
        {
            printf("A ");
            #pragma omp task
            printf("race ");
            #pragma omp task
            printf("car ");
            #pragma omp taskwait
            printf("is fun to watch ");
        }
    }
    printf("\n");
    return 0;
}
