# Exercício 07-04 — Maior elemento com `reduction(max)`

**Arquivo a criar:** `07-04-encontra_max_omp_reduc.c`
**Conceitos:** redução com operador `max`.

## Problema

Mesmo problema do 07-01, agora deixando o OpenMP fazer a redução: use um `parallel for` com **4 threads** e a cláusula de **redução `max`** sobre a variável do maior.

## Requisitos

1. Entrada e vetor iguais ao 07-01.
2. Inicialize o maior com `vetor[0]` e percorra a partir do índice 1.
3. Imprima:
   ```
   PAR REDUCTION: Tam=<tam>, maior=<maior>, Elapsed wall clock time = <tempo>
   ```

## Para refletir

- Com que valor cada cópia privada do maior é inicializada pela redução `max`?
- Tabela final da série 07: sequencial × lock no laço × lock fora × vetor local × reduction, para `tam = 10⁸`.

## Compilação

```
gcc 07-04-encontra_max_omp_reduc.c -o 07-04-encontra_max_omp_reduc -fopenmp
```
