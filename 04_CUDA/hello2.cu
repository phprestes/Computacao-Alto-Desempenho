#include <stdio.h>
#include <stdlib.h>
#include <cuda.h>

__global__ void hello( ) {
    int indice_local = threadIdx.x;
    int indice_global = blockDim.x * blockIdx.x + threadIdx.x;
    int indice_bloco = blockIdx.x;
    int tamanho_grid = gridDim.x;
    printf("Hello from thread: índice global %d, índice local: %d, bloco: %d, tamanho do grid: %d\n", indice_global, indice_local,indice_bloco,tamanho_grid);
}

int main(int argc,char **argv) {
    int blocos=atoi(argv[1]);
    int threads=atoi(argv[2]);
    hello<<<blocos,threads>>>( );
    cudaDeviceSynchronize();
}