# Exercício 08-04b — Texto antes das tasks

**Arquivo a criar:** `08-04b-printstring-par-task.c`
**Conceitos:** código da thread criadora × código das tasks.

## Problema

Igual ao 08-04a, mas dentro do `single`, **antes** de criar as tasks, a thread imprime `A `.

## Saídas possíveis

```
A race car
A car race
```

## Para refletir

Por que `A` sempre aparece primeiro?

## Compilação

```
gcc 08-04b-printstring-par-task.c -o 08-04b-printstring-par-task -fopenmp
```
