#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Wrong arguments. Please use main <amount_of_elements> <seed_for_rand>\n");
        exit(1);
    }

    int n = atoi(argv[1]);
    int seed = atoi(argv[2]);

    int *vetor = (int *) malloc(n * sizeof(int));
    srand(seed);
    for (int i = 0; i < n; i++) {
        vetor[i] = rand() % 10;
    }

    long int soma = 0;
    double ini = omp_get_wtime();
    
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        #pragma omp critical(rc_soma)
        soma += vetor[i];
    }
    printf("Elapsed wall clock time = %.5lf\n", omp_get_wtime() - ini);
    printf("%ld\n", soma);

    free(vetor);
    vetor = NULL;
    return 0;
}