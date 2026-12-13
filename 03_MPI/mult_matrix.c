#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <mpi.h>

#define NUMTHREADS 4

void transpose(int *mat, int n) {
    #pragma omp parallel for schedule(guided) num_threads(NUMTHREADS)
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int aux = mat[i * n + j];
            mat[i * n + j] = mat[j * n + i];
            mat[j * n + i] = aux;
        }
    }
}

void multiplica_bloco(const int *restrict A_local, const int *restrict B_T,
                      int *restrict C_local, int tam_linhas, int n) {
    #pragma omp parallel for collapse(2) num_threads(NUMTHREADS)
    for (int i = 0; i < tam_linhas; i++) {
        for (int j = 0; j < n; j++) {
            const int *restrict linha_A = &A_local[i * n];
            const int *restrict linha_B = &B_T[j * n];
            int soma = 0;

            #pragma omp simd reduction(+:soma)
            for (int k = 0; k < n; k++) {
                soma += linha_A[k] * linha_B[k];
            }

            C_local[i * n + j] = soma;
        }
    }
}

int main(int argc, char *argv[]) {
    int rank, npes, provided;

    MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &npes);

    if (argc < 2) {
        if (rank == 0) printf("Uso: %s <N>\n", argv[0]);
        MPI_Finalize();
        return 1;
    }

    int n = atoi(argv[1]);
    if (n <= 0) {
        MPI_Finalize();
        return 1;
    }

    int base  = n / npes;
    int resto = n % npes;
    int tam_linhas = base + (rank < resto ? 1 : 0);
    int tam_local  = tam_linhas * n;

    int *A = NULL, *C = NULL;
    int *sendcounts = NULL, *displs = NULL;
    int *B = (int *)malloc((size_t)n * n * sizeof(int));

    if (rank == 0) {
        A = (int *)malloc((size_t)n * n * sizeof(int));
        C = (int *)malloc((size_t)n * n * sizeof(int));
        sendcounts = (int *)malloc(npes * sizeof(int));
        displs     = (int *)malloc(npes * sizeof(int));

        #pragma omp parallel for collapse(2) num_threads(NUMTHREADS)
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                A[i * n + j] = i + 1;
                B[i * n + j] = j + 1;
            }
        }

        transpose(B, n);

        int offset = 0;
        for (int i = 0; i < npes; i++) {
            sendcounts[i] = (base + (i < resto ? 1 : 0)) * n;
            displs[i]     = offset;
            offset       += sendcounts[i];
        }
    }

    int *A_local = (int *)malloc((size_t)tam_local * sizeof(int));
    int *C_local = (int *)malloc((size_t)tam_local * sizeof(int));

    MPI_Scatterv(A, sendcounts, displs, MPI_INT,
                 A_local, tam_local, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(B, n * n, MPI_INT, 0, MPI_COMM_WORLD);

    multiplica_bloco(A_local, B, C_local, tam_linhas, n);

    MPI_Gatherv(C_local, tam_local, MPI_INT,
                C, sendcounts, displs, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        free(A);
        free(C);
        free(sendcounts);
        free(displs);
    }

    free(B);
    free(A_local);
    free(C_local);

    MPI_Finalize();
    return 0;
}