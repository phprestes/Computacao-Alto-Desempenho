# Exercício 02-01a — Soma dos elementos de um vetor (sequencial)

**Arquivo a criar:** `02-01a-soma_elementos_vetor_seq_args.c`
**Conceitos:** argumentos de linha de comando, alocação dinâmica, medição de tempo com `omp_get_wtime`.

## Problema

Gere um vetor de inteiros pseudoaleatórios e calcule a soma de todos os elementos **sequencialmente**, medindo o tempo gasto apenas na soma. Esta é a versão base para comparar com as versões paralelas (02-02 e 02-03a).

## Entrada

Dois argumentos na linha de comando:
```
./02-01a-soma_elementos_vetor_seq_args <quantidade_de_elementos> <semente>
```
Se o número de argumentos estiver errado, imprima
`Wrong arguments. Please use main <amount_of_elements> <seed_for_rand>` e encerre.

## Requisitos

1. Aloque dinamicamente um vetor de `int` com o tamanho pedido.
2. Inicialize o gerador com `srand(semente)` e preencha cada posição com `rand() % 10`.
3. Acumule a soma em uma variável `long int` (o total pode estourar um `int`).
4. Meça com `omp_get_wtime()` **somente** o laço da soma (não a geração do vetor).
5. Imprima:
   ```
   Elapsed wall clock time = <tempo com 5 casas>
   <soma>
   ```
6. Libere a memória.

## Validação (glibc/Linux)

| Argumentos       | Soma        |
|------------------|-------------|
| `10 10`          | `61`        |
| `5 2`            | `23`        |
| `100000000 1`    | `450029111` |

## Compilação

```
gcc 02-01a-soma_elementos_vetor_seq_args.c -o 02-01a-soma_elementos_vetor_seq_args -fopenmp
```
