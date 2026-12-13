# Exercício 07-01 — Maior elemento de um vetor (sequencial)

**Arquivo a criar:** `07-01-encontra_max_seq.c`
**Conceitos:** versão base para a série 07 (comparação de sincronizações).

## Problema

Encontre o **maior valor** de um vetor de inteiros. O vetor é montado de forma que a resposta seja conhecida, para validar as versões paralelas.

## Entrada

```
./07-01-encontra_max_seq <tam>
```
Argumentos errados: `Wrong arguments. Please use main <amount_of_elements>` e encerre.

## Requisitos

1. Imprima `Amount of vetor=<tam>`.
2. Aloque vetor de `int` com `tam` posições; todas valem `1`, exceto `vetor[tam/2] = tam`.
3. Meça com `omp_get_wtime()` somente a busca do maior.
4. Imprima:
   ```
   Tam=<tam>, maior=<maior>
   Elapsed wall clock time = <tempo>
   ```

## Validação

`maior` sempre igual a `tam` (para `tam ≥ 2`).

## Compilação

```
gcc 07-01-encontra_max_seq.c -o 07-01-encontra_max_seq -fopenmp
```
