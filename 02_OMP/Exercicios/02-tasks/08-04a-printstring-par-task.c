#include <stdio.h>
#include <omp.h>

int main(void) {
    #pragma omp parallel num_threads(2)
    {
        #pragma omp single
        {
            #pragma omp task
            printf("race ");
            #pragma omp task
            printf("car ");
        }
    }
    printf("\n");
    return 0;
}
