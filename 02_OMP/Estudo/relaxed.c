#include <stdio.h>
#include <omp.h>

// int main() {
//     int data = 0;
//     int flag = 0;

//     #pragma omp parallel num_threads(2) shared(data, flag)
//     {
//         int tid = omp_get_thread_num();

//         if (tid == 0) {
//             // --- Thread 0: PRODUTORA ---
//             data = 42;          // 1. Escreve o dado
//             flag = 1;          // 2. Avisa que o dado está pronto
//         } 
//         else if (tid == 1) {
//             // --- Thread 1: CONSUMIDORA ---
//             // 3. Fica em loop esperando a flag mudar
//             while (flag == 0) {
//                 // Espera ocupada (spin-wait)
//             }
            
//             // 4. Lê o dado
//             printf("Thread 1 leu data = %d\n", data);
//         }
//     }

//     return 0;
// }

#include <stdio.h>
#include <omp.h>

int main() {
    int data = 0;
    int flag = 0;

    #pragma omp parallel num_threads(2) shared(data, flag)
    {
        int tid = omp_get_thread_num();

        if (tid == 0) {
            // --- Thread 0: PRODUTORA ---
            data = 42;

            // Garante que 'data' seja gravado na memória antes de 'flag'
            #pragma omp flush(data)

            flag = 1;

            // Força a atualização de 'flag' para a memória compartilhada
            #pragma omp flush(flag)
        } 
        else if (tid == 1) {
            // --- Thread 1: CONSUMIDORA ---
            while (1) {
                // Invalida a visão temporária e força a leitura real de 'flag'
                #pragma omp flush(flag)
                if (flag == 1) break;
            }

            // Invalida a visão temporária de 'data' para puxar o valor atualizado
            #pragma omp flush(data)

            printf("Thread 1 leu data = %d com sucesso!\n", data);
        }
    }

    return 0;
}