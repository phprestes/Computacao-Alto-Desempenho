#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define NT1 4
#define NT2 2

void doTask(int tasknr, int tid01) {
    int tid02, num_threads02, in_par02;

    printf("  doTask:%d, tid01:%d\n", tasknr, tid01);
    fflush(stdout);

    #pragma omp parallel num_threads(NT2) private(tid02, num_threads02, in_par02)
    {
        tid02 = omp_get_thread_num();
        num_threads02 = omp_get_num_threads();
        in_par02 = omp_in_parallel();

        #pragma omp for
        for (int i = 0; i < NT2; i++) {
            printf("-------- Task%d, thread 2nd level tid01:%d, tid02:%d, in_par02:%d, num_threads02:%d\n",
                   tasknr, tid01, tid02, in_par02, num_threads02);
            fflush(stdout);
        }
    }
}

int main(void) {
    omp_set_nested(1);

    #pragma omp parallel num_threads(NT1)
    {
        int tid01 = omp_get_thread_num();
        int num_threads01 = omp_get_num_threads();
        int in_par01 = omp_in_parallel();
        printf("Thread 1st level==> tid01:%d, in_par01:%d, num_threads01:%d\n", tid01, in_par01, num_threads01);
        fflush(stdout);

        #pragma omp sections
        {
            #pragma omp section
            {
                printf("---main section 1 omp_get_thread_num():%d\n", omp_get_thread_num());
                fflush(stdout);
                doTask(1, tid01);
            }
            #pragma omp section
            {
                printf("---main section 2 omp_get_thread_num():%d\n", omp_get_thread_num());
                fflush(stdout);
                doTask(2, tid01);
            }
            #pragma omp section
            {
                printf("---main section 3 omp_get_thread_num():%d\n", omp_get_thread_num());
                fflush(stdout);
                doTask(3, tid01);
            }
            #pragma omp section
            {
                printf("---main section 4 omp_get_thread_num():%d\n", omp_get_thread_num());
                fflush(stdout);
                doTask(4, tid01);
            }
        }
    }

    return 0;
}
