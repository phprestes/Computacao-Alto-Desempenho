# Exercício 07-02b — Maior elemento com maior local + lock fora do laço

**Arquivo a criar:** `07-02b-encontra_max_omp_shrdmaiorlock.c`
**Conceitos:** acumulador privado por thread, sincronização uma vez por thread.

## Problema

Mesmo problema e mesma saída do 07-02a, mas reduzindo a sincronização: cada thread procura o maior da **sua parte** do vetor numa variável **privada** (`localmaior`) e só no final, protegida pelo lock, compara com o maior global compartilhado.

## Requisitos

1. Igual ao 07-02a em entrada, vetor, número de threads e formato de saída.
2. Dentro do laço dividido: **nenhuma** sincronização.
3. Após o laço (ainda na região paralela): lock → atualiza maior global se `localmaior` for maior → unlock.

## Atenção

Uma variável `private` **não é inicializada** com o valor de fora da região. Garanta que `localmaior` comece com um valor adequado em cada thread (ex.: −1), senão o resultado pode sair errado.

## Para refletir

- Quantas vezes o lock é adquirido agora? Compare tempos com 07-02a e 07-01.

## Compilação

```
gcc 07-02b-encontra_max_omp_shrdmaiorlock.c -o 07-02b-encontra_max_omp_shrdmaiorlock -fopenmp
```
