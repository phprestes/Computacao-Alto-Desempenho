#include <stdio.h>
#include <omp.h>

#define N 16

void testar_escalonamento(const char *nome) {
    printf("\n--- Testando: %s ---\n", nome);
    int alocacao[N];

    // O compilador aplicará a cláusula definida em cada bloco
    #pragma omp parallel num_threads(4) shared(alocacao)
    {
        // ----------------------------------------------------
        // EXEMPLO 1: STATIC sem chunk (divide igualmente N / threads)
        // ----------------------------------------------------
        // #pragma omp for schedule(static)
        
        // ----------------------------------------------------
        // EXEMPLO 2: STATIC com chunk 2 (distribuição Round-Robin)
        // ----------------------------------------------------
        // #pragma omp for schedule(static, 2)
        
        // ----------------------------------------------------
        // EXEMPLO 3: DYNAMIC com chunk 2 (sob demanda)
        // ----------------------------------------------------
        // #pragma omp for schedule(dynamic, 2)

        // ----------------------------------------------------
        // EXEMPLO 4: GUIDED com chunk mínimo 1 (fatia decrescente)
        // ----------------------------------------------------
        // #pragma omp for schedule(guided, 1)
        for (int i = 0; i < N; i++) {
            alocacao[i] = omp_get_thread_num();
        }
    }

    // Exibe qual thread executou cada iteração
    for (int i = 0; i < N; i++) {
        printf("Iteração %2d -> Thread %d\n", i, alocacao[i]);
    }
}

int main() {
    testar_escalonamento("guided, 1");
    return 0;
}