#include <stdio.h>
#include <omp.h>

void print_indent(int level) {
    for (int i = 0; i < level; i++) {
        printf("    │ ");
    }
}

int main() {
    omp_set_max_active_levels(3);

    printf("=== Configurações Iniciais do Runtime ===\n");
    printf("Max Active Levels: %d\n", omp_get_max_active_levels());
    printf("Thread Limit (Global): %d\n", omp_get_thread_limit());
    printf("=========================================\n\n");

    // NÍVEL 1: Solicita 2 threads
    #pragma omp parallel num_threads(2)
    {
        int tid_l1 = omp_get_thread_num();
        int total_l1 = omp_get_num_threads();

        #pragma omp critical
        {
            print_indent(1);
            printf("├─ [Nível 1] Thread %d de %d (Nível Ativo: %d)\n", 
                   tid_l1, total_l1, omp_get_active_level());
        }

        // NÍVEL 2: Cada thread de L1 tenta criar 2 threads (Total potencial: 2 * 2 = 4)
        #pragma omp parallel num_threads(2)
        {
            int tid_l2 = omp_get_thread_num();
            int total_l2 = omp_get_num_threads();

            #pragma omp critical
            {
                print_indent(2);
                printf("├─ [Nível 2] Filho de L1(#%d) -> Thread %d de %d (Nível Ativo: %d)\n",
                       omp_get_ancestor_thread_num(1), tid_l2, total_l2, omp_get_active_level());
            }

            // NÍVEL 3: Cada thread de L2 tenta criar 2 threads (Total potencial: 4 * 2 = 8)
            #pragma omp parallel num_threads(2)
            {
                int tid_l3 = omp_get_thread_num();
                int total_l3 = omp_get_num_threads();

                #pragma omp critical
                {
                    print_indent(3);
                    printf("└─ [Nível 3] Filho de L2(#%d) -> Thread %d de %d (Nível Ativo: %d)\n",
                           omp_get_ancestor_thread_num(2), tid_l3, total_l3, omp_get_active_level());
                }
            }
        }
    }

    return 0;
}