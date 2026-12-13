# Exercício 04 — Multiplicação de matrizes com `collapse`

**Arquivo a criar:** `04-collapse.c`
**Conceitos:** `parallel` + `for` separados, cláusula `collapse`, `omp_get_num_procs`, `omp_get_max_threads`.

## Problema

Calcule o produto `C = A × B`, onde:

- `A` tem dimensão `I × K`, `B` tem `K × J`, `C` tem `I × J`;
- `I = 2`, `K = 1000`, `J = 1000` (matrizes estáticas de `double`).

Preenchimento:
- `A[i][k] = i + 1`
- `B[k][j] = j + 1`

Logo o resultado esperado é `C[i][j] = K · (i+1) · (j+1)`.

## Requisitos

1. Imprima um cabeçalho informando que é o programa `MXM_OPENMP`, o número de processadores disponíveis (`omp_get_num_procs`) e o número máximo de threads (`omp_get_max_threads`).
2. Preencha `A` e `B` sequencialmente.
3. Abra uma região paralela (matrizes compartilhadas, índices privados) e, **dentro dela**, uma diretiva de laço que divida o trabalho dos **dois laços externos (i e j) juntos**, usando `collapse(2)`. O laço em `k` fica dentro, acumulando `C[i][j]`.
4. Meça só o cálculo de `C` e imprima:
   ```
   Loop 03: Elapsed seconds = <tempo>
   ```
5. Finalize com a mensagem `MXM_OPENMP: Normal end of execution.`

## Para refletir

- Com `I = 2`, quantas threads teriam trabalho se só o laço `i` fosse paralelizado? E com `collapse(2)`?
- Por que o laço `k` **não** pode entrar no `collapse`?
- Verifique alguns valores de `C` contra a fórmula acima.

## Compilação

```
gcc 04-collapse.c -o 04-collapse -fopenmp -lm
```
