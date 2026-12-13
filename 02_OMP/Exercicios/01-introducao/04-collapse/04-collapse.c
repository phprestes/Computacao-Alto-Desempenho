#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define I 2
#define K 1000
#define J 1000

double a[I][K], b[K][J], c[I][J];

int main(void) {
    int i, j, k;

    printf("MXM_OPENMP\n");
    printf("  Number of processors available = %d\n", omp_get_num_procs());
    printf("  Number of threads              = %d\n", omp_get_max_threads());

    for (i = 0; i < I; i++) {
        for (k = 0; k < K; k++) {
            a[i][k] = i + 1;
        }
    }
    for (k = 0; k < K; k++) {
        for (j = 0; j < J; j++) {
            b[k][j] = j + 1;
        }
    }

    double ini = omp_get_wtime();

    #pragma omp parallel shared(a, b, c) private(i, j, k)
    {
        // i sozinho tem só 2 iterações; collapse(2) divide as I*J células entre as threads
        #pragma omp for collapse(2)
        for (i = 0; i < I; i++) {
            for (j = 0; j < J; j++) {
                c[i][j] = 0.0;
                for (k = 0; k < K; k++) {
                    c[i][j] += a[i][k] * b[k][j];
                }
            }
        }
    }

    printf("Loop 03: Elapsed seconds = %.5lf\n", omp_get_wtime() - ini);

    printf("C[0][0] = %.1lf (esperado %d)\n", c[0][0], K * 1 * 1);
    printf("C[1][%d] = %.1lf (esperado %d)\n", J - 1, c[1][J - 1], K * 2 * J);

    printf("MXM_OPENMP: Normal end of execution.\n");
    return 0;
}
