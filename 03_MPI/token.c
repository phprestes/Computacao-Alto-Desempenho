// mpirun --oversubscribe -np 2 hello
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mpi.h>

int main(int argc, char* argv[]) {
    int myrank, npes, token;
    MPI_Status status;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &npes);
    MPI_Comm_rank(MPI_COMM_WORLD, &myrank);

    if (npes < 2) {
        if (myrank == 0) printf("Execute com pelo menos 2 processos.\n");
        MPI_Finalize();
        return 1;
    }

    int next = (myrank + 1) % npes;
    int prev = (myrank - 1 + npes) % npes;

    if (myrank == 0) {
        token = 0;
        printf("[Rank %d] Iniciando anel. Enviando token %d para %d\n", myrank, token + 1, next);
        token++;
        MPI_Send(&token, 1, MPI_INT, next, 0, MPI_COMM_WORLD);
        MPI_Recv(&token, 1, MPI_INT, prev, 0, MPI_COMM_WORLD, &status);
        printf("[Rank %d] Anel concluído! Token final: %d vindo de %d\n", myrank, token, prev);
    } else {
        MPI_Recv(&token, 1, MPI_INT, prev, 0, MPI_COMM_WORLD, &status);
        printf("[Rank %d] Recebeu token %d! Passando token %d para rank %d\n", myrank, token, token + 1, next);
        token++;
        MPI_Send(&token, 1, MPI_INT, next, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}