#include <stdio.h>
#include <omp.h>

int main(void) {
    int x = 0;

    #pragma omp parallel num_threads(2)
    {
        #pragma omp single
        {
            printf("A ");
            #pragma omp task depend(out: x)
            printf("race ");
            #pragma omp task depend(in: x)
            printf("car ");
        }
    }
    printf("\n");
    return 0;
}
