#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
#include <string.h>

// base+altura de um bloco (128 KiB) cabem na L2, reaproveitadas pelas 3 tasks
#define BLOCO 16384

// variaveis globais
int *base, *altura;
int *perimetro, *area;
double *diagonal;

void ret_perimetro(int ini, int fim) {
    #pragma omp simd
    for (int i = ini; i < fim; i++) {
        perimetro[i] = base[i] * 2 + altura[i] * 2;
    }
}

void ret_area(int ini, int fim) {
    #pragma omp simd
    for (int i = ini; i < fim; i++) {
        area[i] = base[i] * altura[i];
    }
}

void ret_diagonal(int ini, int fim) {
    #pragma omp simd
    for (int i = ini; i < fim; i++) {
        double num = (pow(base[i], 2) + pow(altura[i], 2));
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

    // cria o pool de threads e mapeia as paginas de saida fora do tempo medido
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < dim; i++) {
        perimetro[i] = 0;
        area[i] = 0;
        diagonal[i] = 0.0;
    }

    int nblocos = (dim + BLOCO - 1) / BLOCO;

    double inicio = omp_get_wtime();

    #pragma omp parallel
    {
        #pragma omp for schedule(static)
        for (int b = 0; b < nblocos; b++) {
            int ini = b * BLOCO;
            int fim = ini + BLOCO < dim ? ini + BLOCO : dim;

            #pragma omp task firstprivate(ini, fim)
            ret_perimetro(ini, fim);

            #pragma omp task firstprivate(ini, fim)
            ret_area(ini, fim);

            #pragma omp task firstprivate(ini, fim)
            ret_diagonal(ini, fim);
        }
    }

    fprintf(stderr, "TEMPO=%.6f\n", omp_get_wtime() - inicio);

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
