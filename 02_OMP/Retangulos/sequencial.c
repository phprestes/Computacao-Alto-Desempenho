#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

int *base, *altura;
int *perimetro, *area;
double *diagonal;

void ret_perimetro(int dim) {
    for (int i = 0; i < dim; i++) {
        perimetro[i] = base[i] * 2 + altura[i] * 2;
    }
}

void ret_area(int dim) {
    for (int i = 0; i < dim; i++) {
        area[i] = base[i] * altura[i];
    }
}

void ret_diagonal(int dim) {
    double num;
    for (int i = 0; i < dim; i++) {
        num = (pow(base[i], 2) + pow(altura[i], 2));
        diagonal[i] = sqrt(num);
    }
}

int main(int argc, char *argv[]) {
    int imprimir = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--print") == 0) imprimir = 1;
    }

    int dim;
    if (scanf("%d", &dim) != 1) {
        fprintf(stderr, "Erro ao ler dim\n");
        return 1;
    }

    base = (int *) malloc(dim * sizeof(int));
    altura = (int *) malloc(dim * sizeof(int));
    perimetro = (int *) malloc(dim * sizeof(int));
    area = (int *) malloc(dim * sizeof(int));
    diagonal = (double *) malloc(dim * sizeof(double));

    for (int i = 0; i < dim; i++) {
        if (scanf("%d %d", &base[i], &altura[i]) != 2) {
            fprintf(stderr, "Erro ao ler elemento %d\n", i);
            return 1;
        }
    }

    // mapeia as paginas de saida fora do tempo medido, como no paralelo
    memset(perimetro, 0, dim * sizeof(int));
    memset(area, 0, dim * sizeof(int));
    memset(diagonal, 0, dim * sizeof(double));

    struct timespec inicio, fim;
    clock_gettime(CLOCK_MONOTONIC, &inicio);

    ret_perimetro(dim);
    ret_area(dim);
    ret_diagonal(dim);

    clock_gettime(CLOCK_MONOTONIC, &fim);
    fprintf(stderr, "TEMPO=%.6f\n",
            (fim.tv_sec - inicio.tv_sec) + (fim.tv_nsec - inicio.tv_nsec) / 1e9);

    if (imprimir) {
        for (int i = 0; i < dim; i++) {
            printf("base[%d]=%d, alt[%d]=%d, per[%d]=%d, area[%d]=%d, diag[%d]=%.2f\n",
                   i, base[i], i, altura[i], i, perimetro[i], i, area[i], i, diagonal[i]);
        }
    }

    free(base);
    free(altura);
    free(perimetro);
    free(area);
    free(diagonal);
    return 0;
}