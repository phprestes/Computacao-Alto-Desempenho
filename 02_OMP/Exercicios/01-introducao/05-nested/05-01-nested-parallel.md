# Exercício 05-01 — Regiões paralelas aninhadas (aninhamento desligado)

**Arquivo a criar:** `05-01-nested-parallel.c`
**Conceitos:** paralelismo aninhado, `omp_set_nested`, `omp_in_parallel`, `firstprivate`.

## Problema

Crie uma região paralela dentro de outra e observe o que o runtime faz quando o **paralelismo aninhado está desabilitado**.

## Requisitos

1. Constantes: `NT1 = 2` (threads do 1º nível) e `NT2 = 4` (threads pedidas no 2º nível).
2. No início, **desabilite** o aninhamento (`omp_set_nested(0)`).
3. Região de 1º nível com `NT1` threads. Cada thread obtém (em variáveis locais ao bloco) seu id, o nº de threads e o valor de `omp_in_parallel()`, e imprime:
   ```
   Thread 1st level=>tid01:<id>, in_par01:<0/1>, num_th01:<n>
   ```
4. Dentro dela, abra uma região de 2º nível pedindo `NT2` threads, levando o id do 1º nível como **cópia inicializada** (`firstprivate`). Cada thread imprime:
   ```
   ----------Thread 2nd level=>tid01:<id1>, tid02:<id2>, in_par02:<0/1>, num_th02:<n>
   ```
5. Use `fflush` após cada `printf` para reduzir embaralhamento.

## Saída esperada (ordem pode variar)

```
Thread 1st level=>tid01:0, in_par01:1, num_th01:2
Thread 1st level=>tid01:1, in_par01:1, num_th01:2
----------Thread 2nd level=>tid01:0, tid02:0, in_par02:1, num_th02:1
----------Thread 2nd level=>tid01:1, tid02:0, in_par02:1, num_th02:1
```

## Para refletir

- Por que o 2º nível tem só 1 thread mesmo pedindo 4?
- Troque para `omp_set_nested(1)` e preveja a saída (quantas linhas de 2º nível?).

## Compilação

```
gcc 05-01-nested-parallel.c -o 05-01-nested-parallel -fopenmp
```
