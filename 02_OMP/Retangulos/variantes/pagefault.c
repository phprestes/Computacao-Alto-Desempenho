#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/resource.h>
static double agora(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static long faults(void){struct rusage r;getrusage(RUSAGE_SELF,&r);return r.ru_minflt;}
int main(void){
    size_t tam = 160u << 20;
    double t = agora(); long f = faults();
    char *p = malloc(tam);
    printf("malloc:          %8.3f ms  %6ld page faults\n", (agora()-t)*1e3, faults()-f);
    t = agora(); f = faults();
    memset(p, 1, tam); __asm__ volatile("" ::: "memory");
    printf("1a escrita:      %8.3f ms  %6ld page faults\n", (agora()-t)*1e3, faults()-f);
    t = agora(); f = faults();
    memset(p, 2, tam); __asm__ volatile("" ::: "memory");
    printf("2a escrita:      %8.3f ms  %6ld page faults\n", (agora()-t)*1e3, faults()-f);
    printf("(%d)\n", p[tam / 2]);
    free(p);
    return 0;
}
