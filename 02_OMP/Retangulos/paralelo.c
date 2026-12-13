#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
#include <string.h>

int *base, *altura;
int *perimetro, *area;
double *diagonal;

// funcoes por elemento: o laco unico le base/altura uma so vez da memoria
#pragma omp declare simd linear(i:1)
static inline void ret_perimetro(int i) {
    perimetro[i] = base[i] * 2 + altura[i] * 2;
}

#pragma omp declare simd linear(i:1)
static inline void ret_area(int i) {
    area[i] = base[i] * altura[i];
}

#pragma omp declare simd linear(i:1)
static inline void ret_diagonal(int i) {
    double b = base[i], h = altura[i];
    diagonal[i] = sqrt(b * b + h * h);
}

int main(int argc, char *argv[]) {
    int imprimir = 0;
    for (int i = 1; i < argc; i++) if (strcmp(argv[i], "--print") == 0) imprimir = 1;

    int dim;
    if (scanf("%d", &dim) != 1) { fprintf(stderr, "Erro dim\n"); return 1; }
    base = malloc(dim * sizeof(int)); altura = malloc(dim * sizeof(int));
    perimetro = malloc(dim * sizeof(int)); area = malloc(dim * sizeof(int));
    diagonal = malloc(dim * sizeof(double));
    for (int i = 0; i < dim; i++)
        if (scanf("%d %d", &base[i], &altura[i]) != 2) { fprintf(stderr, "Erro %d\n", i); return 1; }

    // fora do tempo: cria o pool de threads e forca o kernel a mapear as paginas de saida
    #pragma omp parallel
    #pragma omp single
    {
        #pragma omp task
        memset(perimetro, 0, dim * sizeof(int));
        #pragma omp task
        memset(area, 0, dim * sizeof(int));
        #pragma omp task
        memset(diagonal, 0, dim * sizeof(double));
    }

    double inicio = omp_get_wtime();

    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dim; i++) {
        ret_perimetro(i);
        ret_area(i);
        ret_diagonal(i);
    }

    fprintf(stderr, "TEMPO=%.6f\n", omp_get_wtime() - inicio);

    if (imprimir)
        for (int i = 0; i < dim; i++)
            printf("base[%d]=%d, alt[%d]=%d, per[%d]=%d, area[%d]=%d, diag[%d]=%.2f\n",
                   i, base[i], i, altura[i], i, perimetro[i], i, area[i], i, diagonal[i]);

    free(base); free(altura); free(perimetro); free(area); free(diagonal);
    return 0;
}
