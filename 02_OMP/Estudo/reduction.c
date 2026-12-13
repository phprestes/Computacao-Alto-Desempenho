#include <stdio.h>
#include <omp.h>

#define N 8

int main() {
    int vetor[N] = {10, 20, 30, 40, 50, 60, 70, 80};
    int fator_base = 5;      // Valor inicial que cada thread precisará ler
    long long soma_total = 0; // Acumulador final

    // Região paralela combinando as cláusulas:
    // 1. default(none): obriga a classificar explicitamente cada variável externa usada
    // 2. shared: vetor é apenas lido, pode ser compartilhado por todos
    // 3. firstprivate: cada thread recebe sua própria cópia de fator_base inicializada com 5
    // 4. reduction(+: soma_total): cria cópias privadas inicializadas em 0 e soma tudo ao final
    #pragma omp parallel default(none) \
                         shared(vetor) \
                         firstprivate(fator_base) \
                         reduction(+: soma_total) \
                         num_threads(4)
    {
        int tid = omp_get_thread_num();

        // Alteração puramente local: cada thread ajusta sua cópia do fator_base
        // Graças ao firstprivate, o valor original (5) fora do bloco não é afetado
        fator_base += tid;

        #pragma omp for
        for (int i = 0; i < N; i++) {
            // soma_total aqui é a cópia privada local de cada thread
            soma_total += (vetor[i] * fator_base);
        }

        #pragma omp critical
        {
            printf("[Thread %d] usou fator_base local = %d\n", tid, fator_base);
        }
    } // Barreira implícita: o runtime soma todas as cópias privadas em 'soma_total'

    printf("\n=== Resultados Finais ===\n");
    printf("Soma total acumulada: %lld\n", soma_total);
    printf("fator_base original no final: %d (inalterado)\n", fator_base);

    return 0;
}