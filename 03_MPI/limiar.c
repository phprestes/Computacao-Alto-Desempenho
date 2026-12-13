#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char **argv) {
    int n, k, npes, rank;
    int *vet = NULL, *send_tam = NULL, *offset_vet = NULL;
    int *recv_counts = NULL, *recv_displs = NULL;
    int *vet_resposta = NULL;
    int tam_resposta = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &npes);

    // 1. Leitura de entrada apenas no Processo 0
    if (rank == 0) {
        scanf("%d %d", &n, &k);
        vet = (int *)malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) {
            scanf("%d", &vet[i]);
        }
        k = vet[k]; // Guarda o valor do limiar

        // Monta os vetores de tamanho e deslocamento para o Scatterv
        send_tam   = (int *)malloc(npes * sizeof(int));
        offset_vet = (int *)malloc(npes * sizeof(int));
        int base = n / npes;
        int resto = n % npes;
        int desloc = 0;
        for (int i = 0; i < npes; i++) {
            send_tam[i] = base + (i < resto ? 1 : 0);
            offset_vet[i] = desloc;
            desloc += send_tam[i];
        }
    }

    // 2. Broadcast de n e do valor do limiar (k)
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&k, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // 3. Cálculo do tamanho local e do offset global de cada processo
    int base  = n / npes;
    int resto = n % npes;
    int tam   = base + (rank < resto ? 1 : 0);
    int off   = rank * base + (rank < resto ? rank : resto);

    int *vet_dest = (int *)malloc(tam * sizeof(int));

    // 4. Distribuição das fatias do vetor
    MPI_Scatterv(vet, send_tam, offset_vet, MPI_INT,
                 vet_dest, tam, MPI_INT, 0, MPI_COMM_WORLD);

    // 5. Processamento local
    int *vet_resp = (int *)malloc(tam * sizeof(int));
    int count = 0;
    for (int i = 0; i < tam; i++) {
        if (vet_dest[i] > k) {
            vet_resp[count++] = i + off;
        }
    }

    // 6. Coleta das quantidades encontradas por cada processo
    if (rank == 0) {
        recv_counts = (int *)malloc(npes * sizeof(int));
        recv_displs = (int *)malloc(npes * sizeof(int));
    }
    MPI_Gather(&count, 1, MPI_INT, recv_counts, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // 7. Monta os deslocamentos da resposta e aloca o vetor final no Processo 0
    if (rank == 0) {
        for (int i = 0; i < npes; i++) {
            recv_displs[i] = tam_resposta;
            tam_resposta += recv_counts[i];
        }
        if (tam_resposta > 0) {
            vet_resposta = (int *)malloc(tam_resposta * sizeof(int));
        }
    }

    // 8. Coleta das posições finais em ordem de rank
    MPI_Gatherv(vet_resp, count, MPI_INT,
                vet_resposta, recv_counts, recv_displs, MPI_INT, 0, MPI_COMM_WORLD);

    // 9. Impressão da saída (com espaço em branco extra no fim das linhas)
    if (rank == 0) {
        printf("%d \n", tam_resposta);
        for (int i = 0; i < tam_resposta; i++) {
            printf("%d ", vet_resposta[i]);
        }
        printf("\n");

        free(vet);
        free(send_tam);
        free(offset_vet);
        free(recv_counts);
        free(recv_displs);
        free(vet_resposta);
    }

    free(vet_dest);
    free(vet_resp);

    MPI_Finalize();
    return 0;
}