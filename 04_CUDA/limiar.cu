#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>

#define BLOCK_SIZE 16

typedef struct {
    long long diff;
    int maior;
    int menor;
} MelhorPar;

__global__ void maiorDiferencaKernel(const int *mat, int rows, int cols, MelhorPar *out_blocos) {
    __shared__ MelhorPar sdata[BLOCK_SIZE * BLOCK_SIZE];

    // Coordenadas globais da célula (2D)
    int c = blockIdx.x * blockDim.x + threadIdx.x;
    int r = blockIdx.y * blockDim.y + threadIdx.y;

    // Índice linear da thread dentro do bloco (0 a 255)
    int tid = threadIdx.y * blockDim.x + threadIdx.x;

    // Inicializa com valor neutro (caso a thread esteja fora dos limites da matriz)
    MelhorPar local;
    local.diff = -1;
    local.maior = 0;
    local.menor = 0;

    // 1. Cada thread calcula a maior diferença da sua célula com seus até 8 vizinhos
    if (r < rows && c < cols) {
        int val = mat[r * cols + c];

        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {
                if (dr == 0 && dc == 0) continue;

                int nr = r + dr;
                int nc = c + dc;

                // Sem bordas circulares: ignora vizinhos fora da matriz
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    int viz = mat[nr * cols + nc];
                    int ma = (val > viz) ? val : viz;
                    int me = (val > viz) ? viz : val;
                    long long d = (long long)ma - (long long)me;

                    if (d > local.diff) {
                        local.diff = d;
                        local.maior = ma;
                        local.menor = me;
                    }
                }
            }
        }
    }

    // Grava o melhor par da thread na memória compartilhada e sincroniza o bloco
    sdata[tid] = local;
    __syncthreads();

    // 2. Redução paralela dois a dois em O(log n) dentro do bloco
    for (int stride = (BLOCK_SIZE * BLOCK_SIZE) / 2; stride > 0; stride >>= 1) {
        if (tid < stride) {
            if (sdata[tid + stride].diff > sdata[tid].diff) {
                sdata[tid] = sdata[tid + stride];
            }
        }
        __syncthreads();
    }

    // 3. Apenas a thread 0 do bloco escreve o vencedor do bloco na memória global
    if (tid == 0) {
        int bid = blockIdx.y * gridDim.x + blockIdx.x;
        out_blocos[bid] = sdata[0];
    }
}

int main(void) {
    int rows, cols;
    if (scanf("%d %d", &rows, &cols) != 2) {
        return 1;
    }

    size_t total_elems = (size_t)rows * cols;
    size_t bytes_mat = total_elems * sizeof(int);

    int *h_mat = (int *)malloc(bytes_mat);
    if (!h_mat) return 1;

    for (size_t i = 0; i < total_elems; i++) {
        if (scanf("%d", &h_mat[i]) != 1) {
            free(h_mat);
            return 1;
        }
    }

    // Configuração da grid 2D (1 thread por célula)
    dim3 blockDim(BLOCK_SIZE, BLOCK_SIZE);
    dim3 gridDim((cols + BLOCK_SIZE - 1) / BLOCK_SIZE,
                 (rows + BLOCK_SIZE - 1) / BLOCK_SIZE);

    int num_blocos = gridDim.x * gridDim.y;
    size_t bytes_out = (size_t)num_blocos * sizeof(MelhorPar);

    // Alocação na GPU
    int *d_mat = NULL;
    MelhorPar *d_out_blocos = NULL;
    cudaMalloc((void **)&d_mat, bytes_mat);
    cudaMalloc((void **)&d_out_blocos, bytes_out);

    // Cópia da matriz para a GPU
    cudaMemcpy(d_mat, h_mat, bytes_mat, cudaMemcpyHostToDevice);

    // Execução do kernel
    maiorDiferencaKernel<<<gridDim, blockDim>>>(d_mat, rows, cols, d_out_blocos);

    // Cópia apenas do resultado reduzido de cada bloco de volta para a CPU
    MelhorPar *h_out_blocos = (MelhorPar *)malloc(bytes_out);
    cudaMemcpy(h_out_blocos, d_out_blocos, bytes_out, cudaMemcpyDeviceToHost);

    // Redução final na CPU entre os vencedores de cada bloco
    MelhorPar melhor_global = h_out_blocos[0];
    for (int i = 1; i < num_blocos; i++) {
        if (h_out_blocos[i].diff > melhor_global.diff) {
            melhor_global = h_out_blocos[i];
        }
    }

    // Saída no formato exato: maior, espaço, menor, espaço, quebra de linha
    printf("%d %d \n", melhor_global.maior, melhor_global.menor);

    // Liberação de memória
    cudaFree(d_mat);
    cudaFree(d_out_blocos);
    free(h_mat);
    free(h_out_blocos);

    return 0;
}