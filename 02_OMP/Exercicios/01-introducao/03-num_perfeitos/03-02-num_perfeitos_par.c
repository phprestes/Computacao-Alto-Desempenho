#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Wrong arguments. Please use main <amount_of_elements>\n");
        exit(1);
    }

    int n = atoi(argv[1]);

    double ini = omp_get_wtime();

    #pragma omp parallel for num_threads(4) schedule(guided, 250)
    for (int i = 1; i < n; i++) {
        int soma = 0;
        for (int j = 1; j < i; j++) {
            if (i % j == 0) soma += j;
        }
        if (soma == i) {
            printf("%d é perfeito.\n", i);
        }
    }

    printf("Done. Elapsed wall clock time = %.5lf\n", omp_get_wtime() - ini);
    return 0;
}