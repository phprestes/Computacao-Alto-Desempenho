# Exercício 07-03 — Maior elemento com vetor de maiores locais

**Arquivo a criar:** `07-03-encontra_max_omp_vetlocalmaior.c`
**Conceitos:** vetor compartilhado indexado pelo id da thread, redução manual, *false sharing*.

## Problema

Mesmo problema do 07-01, com **8 threads**, sem locks: cada thread guarda seu maior parcial numa posição própria de um vetor compartilhado `local_maior[T]` (indexado pelo id da thread). Depois da região paralela, a thread mestre percorre esse vetor e obtém o maior global.

## Requisitos

1. Entrada e vetor iguais ao 07-01.
2. `local_maior` iniciado com 0 em todas as posições.
3. Região paralela com `T` threads; laço dividido; cada thread atualiza apenas `local_maior[meu_id]`.
4. Após a região: redução sequencial sobre `local_maior`.
5. Imprima:
   ```
   OMP Vet Maior Local: Tam=<tam>, Num_Threads=<n>, maior=<maior>, Elapsed wall clock time = <tempo>
   ```

## Para refletir

- Por que não há condição de corrida aqui?
- As posições de `local_maior` ficam na mesma linha de cache. Que efeito isso tem no desempenho (*false sharing*)? Como mitigar (ex.: padding, variável local temporária)?
- Compare tempos com 07-02a, 07-02b e 07-04.

## Compilação

```
gcc 07-03-encontra_max_omp_vetlocalmaior.c -o 07-03-encontra_max_omp_vetlocalmaior -fopenmp
```
