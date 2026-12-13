# Exercício 08-05b — `taskwait`

**Arquivo a criar:** `08-05b-printstring-par-taskwait.c`
**Conceitos:** diretiva `taskwait`.

## Problema

Modifique o 08-05a para que `is fun to watch ` seja impresso **somente depois** que as duas tasks filhas terminarem, sem forçar ordem entre `race` e `car`.

## Saídas possíveis

```
A race car is fun to watch
A car race is fun to watch
```

## Para refletir

- `taskwait` espera **quais** tasks? Todas do programa ou só as filhas da task atual?
- Diferença entre `taskwait` e `barrier`.

## Compilação

```
gcc 08-05b-printstring-par-taskwait.c -o 08-05b-printstring-par-taskwait -fopenmp
```
