#include <stdio.h>
#include <omp.h>

// 1. Declaramos uma variável global
int contador_global = 100;

// 2. Transformamos essa variável em 'threadprivate'
// Cada thread terá sua própria instância separada dessa variável na memória
#pragma omp threadprivate(contador_global)

int main() {
    omp_set_num_threads(3);

    printf("=== PARTE 1: Inicialização e modificação independente ===\n");
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        // Cada thread soma seu ID ao seu contador privado
        contador_global += tid;
        printf("Região 1 -> Thread %d tem contador_global = %d\n", tid, contador_global);
    }
    // A região paralela termina aqui, mas as threads NÃO perdem esses valores!

    printf("\n=== FORA DA REGIÃO PARALELA (Executado apenas pela Thread Mestre 0) ===\n");
    // A thread 0 altera sua própria cópia para 999
    contador_global = 999;
    printf("Thread 0 alterou seu contador_global para: %d\n", contador_global);

    printf("\n=== PARTE 2: Nova região paralela SEM copyin ===\n");
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        // As threads 1 e 2 ainda lembram dos valores que tinham na Parte 1!
        printf("Região 2 (sem copyin) -> Thread %d tem contador_global = %d\n", tid, contador_global);
    }

    printf("\n=== PARTE 3: Nova região paralela COM copyin ===\n");
    // A cláusula copyin(contador_global) faz um broadcast:
    // Pega o valor da Thread 0 (999) e sobrescreve nas Threads 1 e 2
    #pragma omp parallel copyin(contador_global)
    {
        int tid = omp_get_thread_num();
        printf("Região 3 (com copyin) -> Thread %d recebeu contador_global = %d\n", tid, contador_global);
    }

    return 0;
}