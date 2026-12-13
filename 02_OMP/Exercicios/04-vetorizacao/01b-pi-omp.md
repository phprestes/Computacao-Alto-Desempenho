# Exercício 01b — Cálculo de π com `parallel for simd`

**Arquivo a criar:** `01b-pi-omp.c`
**Conceitos:** `simd`, `parallel for`, `parallel for simd`, redução.

## Problema

Mesmo cálculo do 01a (mesmas constantes, mesma saída `O valor de PI é: 3.141593`), agora com OpenMP combinando **threads e vetorização** no mesmo laço.

## Requisitos

1. `x` deve ser privada; a soma deve ser uma **redução `+`**.
2. Implemente três variantes (troque a diretiva e compare):
   - só vetorização (`simd`);
   - só threads (`parallel for`);
   - ambos (`parallel for simd`) — versão final.

## Experimento

```
gcc -fopenmp 01b-pi-omp.c -o 01b-pi-omp
gcc -O3 -fopt-info-vec-optimized -fopenmp 01b-pi-omp.c -o 01b-pi-omp
gcc -O3 -fopt-info-vec-optimized -ffast-math -fopenmp 01b-pi-omp.c -o 01b-pi-omp
```

Monte uma tabela de tempos (variante × flags) incluindo o sequencial do 01a.

## Para refletir

- Por que com `omp simd` o compilador vetoriza mesmo sem `-ffast-math`?
- O valor de π muda nas últimas casas entre as versões? Por quê?
