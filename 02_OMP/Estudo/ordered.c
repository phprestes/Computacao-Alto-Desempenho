#include <stdio.h>
#include <math.h>
#include <omp.h>

#define N 8

double calculo_pesado(int x) {
    // Simula uma conta demorada que pode rodar em paralelo
    return sqrt(x * 12345.67);
}

int main() {
    double resultados[N];

    // 1. Avisa o for que ele terá um bloco ordenado
    #pragma omp parallel for ordered schedule(dynamic) num_threads(4)
    for (int i = 0; i < N; i++) {
        // --- PARTE 1: Paralela ---
        // Várias threads calculam ao mesmo tempo fora de ordem
        resultados[i] = calculo_pesado(i);

        // --- PARTE 2: Ordenada ---
        // Apenas uma thread entra aqui por vez, na ordem exata de 'i'
        #pragma omp ordered
        {
            printf("Iteração %d (finalizada pela Thread %d): resultado = %.2f\n",
                   i, omp_get_thread_num(), resultados[i]);
        }
    }

    return 0;
}