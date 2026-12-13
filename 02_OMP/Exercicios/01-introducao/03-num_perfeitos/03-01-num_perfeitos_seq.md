# Exercício 03-01 — Números perfeitos (sequencial)

**Arquivo a criar:** `03-01-num_perfeitos_seq.c`
**Conceitos:** laços aninhados, medição de tempo.

## Problema

Um número é **perfeito** quando é igual à soma de seus divisores próprios (divisores positivos menores que ele). Ex.: 6 = 1 + 2 + 3; 28 = 1 + 2 + 4 + 7 + 14.

Escreva um programa que encontre e imprima todos os números perfeitos no intervalo `[1, num)`, testando cada candidato por **força bruta** (percorrendo todos os possíveis divisores de 1 até o candidato − 1).

## Entrada

```
./03-01-num_perfeitos_seq <num>
```
Com argumentos errados: `Wrong arguments. Please use main <amount_of_elements>` e encerre.

## Saída

Para cada perfeito encontrado:
```
<n> é perfeito.
```
No final:
```
Done. Elapsed wall clock time = <tempo com 5 casas>
```
Meça o tempo com `omp_get_wtime()` englobando toda a busca.

## Validação

| `num`    | Perfeitos impressos       |
|----------|---------------------------|
| 10       | 6                         |
| 1000     | 6, 28, 496                |
| 10000    | 6, 28, 496, 8128          |
| 100000   | 6, 28, 496, 8128          |

## Para refletir

- Qual a complexidade do algoritmo em função de `num`?
- O custo de testar o candidato `i` é igual para todos os `i`? (Isso será importante no 03-02.)

## Compilação

```
gcc 03-01-num_perfeitos_seq.c -o 03-01-num_perfeitos_seq -fopenmp
```
