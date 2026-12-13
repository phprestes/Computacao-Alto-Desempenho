# Exercício 07-00b — Lock aninhável (nest lock)

**Arquivo a criar:** `07-00b-nested_example.c`
**Conceitos:** `omp_nest_lock_t` e funções `*_nest_lock`, reentrância.

## Problema

A mesma thread precisa adquirir o mesmo lock **duas vezes** (uma no laço, outra dentro de uma função chamada com o lock já em posse). Com lock simples isso trava; com lock aninhável funciona.

## Requisitos

1. Lock aninhável global.
2. Função `Test(int i)`: adquire o lock, imprime
   ```
   Thread <id> - starting nested locked region. i = <i>
   Thread <id> - ending nested locked region. i = <i>
   ```
   e libera o lock.
3. `main`: região paralela com 4 threads; cada uma, para `i = 0..4`: adquire o lock, chama `Test(i)` **somente se `i % 3 != 0`**, libera o lock.

## Resultado esperado

Por thread, chamadas com `i = 1, 2, 4` → 12 pares de linhas no total, nunca intercalados.

## Para refletir

- Troque para lock simples: o que acontece? Por quê?
- Quantas vezes uma thread precisa liberar um nest lock para que outra consiga adquiri-lo?

## Compilação

```
gcc 07-00b-nested_example.c -o 07-00b-nested_example -fopenmp
```
