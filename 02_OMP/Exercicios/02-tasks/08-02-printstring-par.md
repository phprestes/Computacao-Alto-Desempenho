# Exercício 08-02 — "race car" em região paralela

**Arquivo a criar:** `08-02-printstring-par.c`
**Conceitos:** região paralela replica o código.

## Problema

Coloque os dois `printf` (`race ` e `car `) dentro de uma região paralela com **2 threads**. A quebra de linha fica **fora** da região paralela.

## Saídas possíveis

```
race car race car      (mais comum)
race race car car      (também possível)
```

## Para refletir

- Por que o texto aparece duplicado?
- Liste todas as ordens possíveis. Alguma saída poderia começar com `car`?
- Esta versão resolve o problema original? (Não: ela **replica** o trabalho, não o divide.)

## Compilação

```
gcc 08-02-printstring-par.c -o 08-02-printstring-par -fopenmp
```
