#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <omp.h>

// Função auxiliar para ordenar a saída final no rank 0
int cmp_int(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

int main(int argc, char *argv[]) {
    int rank, npes, provided;
    int max_n = 0;

    MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &npes);

    if (rank == 0) {
        scanf("%d", &max_n);
        printf("max = %d\n", max_n);
    }

    MPI_Bcast(&max_n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Tamanho máximo possível de elementos que este processo vai testar
    int max_local = (max_n / npes) + 1;
    int *vet_resp = (int *)malloc(max_local * sizeof(int));
    int count = 0;

    // Distribuição cíclica no MPI (i += npes) + balanceamento guided no OpenMP
    #pragma omp parallel for schedule(guided)
    for (int i = rank + 1; i <= max_n; i += npes) {
        if (i <= 1) continue; // 1 não é número perfeito

        int soma = 1; // 1 é sempre divisor próprio para i > 1
        for (int j = 2; j * j <= i; j++) {
            if (i % j == 0) {
                soma += j;
                if (j != i / j) { // Evita somar a raiz duas vezes (ex: 6*6 = 36)
                    soma += i / j;
                }
            }
        }

        if (soma == i) {
            #pragma omp critical
            {
                vet_resp[count++] = i;
            }
        }
    }

    int *recv_count   = NULL;
    int *recv_displs  = NULL;
    int *vet_resposta = NULL;
    int tam_resposta  = 0;

    if (rank == 0) {
        recv_count  = (int *)malloc(npes * sizeof(int));
        recv_displs = (int *)malloc(npes * sizeof(int));
    }

    MPI_Gather(&count, 1, MPI_INT, recv_count, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        for (int i = 0; i < npes; i++) {
            recv_displs[i] = tam_resposta;
            tam_resposta += recv_count[i];
        }
        if (tam_resposta > 0) {
            vet_resposta = (int *)malloc(tam_resposta * sizeof(int));
        }
    }

    MPI_Gatherv(vet_resp, count, MPI_INT,
                vet_resposta, recv_count, recv_displs, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        // Como a distribuição é cíclica e o OpenMP é dinâmico, ordenamos antes de imprimir
        if (tam_resposta > 1) {
            qsort(vet_resposta, tam_resposta, sizeof(int), cmp_int);
        }

        printf("Total encontrados: %d\n", tam_resposta);
        for (int i = 0; i < tam_resposta; i++) {
            printf("%d ", vet_resposta[i]);
        }
        printf("\n");

        free(recv_count);
        free(recv_displs);
        free(vet_resposta);
    }

    free(vet_resp);

    MPI_Finalize();
    return 0;
}