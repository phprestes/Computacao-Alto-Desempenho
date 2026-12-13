# Exercício 07-02a — Maior elemento com lock dentro do laço

**Arquivo a criar:** `07-02a-encontra_max_omp_shrdmaiorlock.c`
**Conceitos:** variável compartilhada protegida por lock, custo de sincronização por iteração.

## Problema

Mesmo problema do 07-01 (mesma entrada, mesmo vetor), paralelizado com **8 threads** (`T = 8`). O maior global é uma variável **compartilhada** (iniciada em −1). Cada comparação/atualização dela deve ser protegida por um **lock OpenMP**, adquirido e liberado **a cada iteração** do laço.

## Requisitos

1. Mesma validação de entrada e montagem do vetor do 07-01.
2. Crie e inicialize um `omp_lock_t`.
3. Região paralela com `T` threads; registre o número de threads numa variável para imprimir depois.
4. Divida o laço entre as threads; em cada iteração: lock → compara/atualiza maior → unlock.
5. Imprima:
   ```
   OMP SHD LOCK: Tam=<tam>, Num_Threads=<n>, maior=<maior>, Elapsed wall clock time = <tempo>
   ```

## Para refletir

- Compare o tempo com o sequencial para `tam = 10⁸`. Por que piora tanto?
- O lock é realmente necessário em toda iteração?

## Compilação

```
gcc 07-02a-encontra_max_omp_shrdmaiorlock.c -o 07-02a-encontra_max_omp_shrdmaiorlock -fopenmp
```
