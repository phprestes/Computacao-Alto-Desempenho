# Exercício 08-03 — "race car" com `single`

**Arquivo a criar:** `08-03-printstring-par-single.c`
**Conceitos:** diretiva `single`.

## Problema

Partindo do 08-02 (região paralela com 2 threads), garanta que **apenas uma thread** execute os dois `printf`, mesmo havendo 2 threads na equipe.

## Saída (única possível)

```
race car
```

## Para refletir

- Qual thread executa o bloco? É sempre a mesma?
- Existe barreira implícita no final do `single`? O que a outra thread faz enquanto isso?

## Compilação

```
gcc 08-03-printstring-par-single.c -o 08-03-printstring-par-single -fopenmp
```
