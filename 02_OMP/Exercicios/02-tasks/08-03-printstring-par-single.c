#include <stdio.h>
#include <omp.h>

int main(void) {
    #pragma omp parallel num_threads(2)
    {
        #pragma omp single
        {
            printf("race ");
            printf("car ");
        }
    }
    printf("\n");
    return 0;
}
