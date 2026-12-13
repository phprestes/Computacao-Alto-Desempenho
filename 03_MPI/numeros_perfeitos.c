#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <omp.h>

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

    int base   = max_n / npes;
    int resto  = max_n % npes;
    int tam    = base + (rank < resto ? 1 : 0);
    int offset = rank * base + (rank < resto ? rank : resto);

    int *vet_resp = (int *)malloc(tam * sizeof(int));
    int count = 0;

    // Intervalo de 1 até max_n (evita testar o 0)
    #pragma omp parallel for schedule(dynamic)
    for (int i = offset + 1; i <= offset + tam; i++) {
        int soma = 0;
        for (int j = 1; j <= i / 2; j++) {
            if (i % j == 0) soma += j;
        }
        if (soma == i) {
            #pragma omp critical
            vet_resp[count++] = i;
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