#include <stdio.h>
#include <omp.h>

#define N 10

int main() {
    // Vetor com pares e ímpares misturados
    int vetor[N] = {12, 5, 44, 7, 88, 3, 22, 11, 9, 15};
    // Note que os últimos elementos (índices 7, 8, 9) são ímpares!

    int ultimo_par = -1;
    int indice_do_ultimo_par = -1;

    // OpenMP 5.0+: lastprivate com modificador conditional:
    #pragma omp parallel for num_threads(4) \
        lastprivate(conditional: ultimo_par, indice_do_ultimo_par)
    for (int i = 0; i < N; i++) {
        if (vetor[i] % 2 == 0) {
            // Nem todas as iterações entram aqui.
            // O runtime garante que as variáveis retenham a atribuição
            // correspondente ao maior índice 'i' sequencial que entrou no if.
            ultimo_par = vetor[i];
            indice_do_ultimo_par = i;
        }
    }

    printf("=== Resultado com lastprivate(conditional:) ===\n");
    printf("Último elemento par encontrado: %d\n", ultimo_par);
    printf("Índice em que ele ocorreu: %d\n", indice_do_ultimo_par);

    return 0;
}