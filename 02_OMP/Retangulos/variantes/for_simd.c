#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
#include <string.h>

int *base, *altura;
int *perimetro, *area;
double *diagonal;

void ret_perimetro(int dim) {
    #pragma omp parallel for simd
    for (int i = 0; i < dim; i++) {
        perimetro[i] = base[i] * 2 + altura[i] * 2;
    }
}

void ret_area(int dim) {
    #pragma omp parallel for simd
    for (int i = 0; i < dim; i++) {
        area[i] = base[i] * altura[i];
    }
}

void ret_diagonal(int dim) {
    #pragma omp parallel for simd
    for (int i = 0; i < dim; i++) {
        double num = (pow(base[i], 2) + pow(altura[i], 2));
        diagonal[i] = sqrt(num);
    }
}

int main(int argc, char *argv[]) {
    int imprimir = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--print") == 0) imprimir = 1;
    }

    omp_set_max_active_levels(2);

    int dim;
    if (scanf("%d", &dim) != 1) return 1;

    base = (int *) malloc(dim * sizeof(int));
    altura = (int *) malloc(dim * sizeof(int));
    perimetro = (int *) malloc(dim * sizeof(int));
    area = (int *) malloc(dim * sizeof(int));
    diagonal = (double *) malloc(dim * sizeof(double));

    for (int i = 0; i < dim; i++) {
        if (scanf("%d %d", &base[i], &altura[i]) != 2) return 1;
    }

    double inicio = omp_get_wtime();

    #pragma omp parallel
    {
        #pragma omp single
        {
            #pragma omp task
            { ret_perimetro(dim); }

            #pragma omp task
            { ret_area(dim); }

            #pragma omp task
            { ret_diagonal(dim); }

            #pragma omp taskwait
        }
    }

    fprintf(stderr, "TEMPO=%.6f\n", omp_get_wtime() - inicio);

    if (imprimir) {
        for (int i = 0; i < dim; i++) {
            printf("base[%d]=%d, alt[%d]=%d, per[%d]=%d, area[%d]=%d, diag[%d]=%.2f\n",
                   i, base[i], i, altura[i], i, perimetro[i], i, area[i], i, diagonal[i]);
        }
    }
    return 0;
}
