# Exercício 08-05a — Sufixo após criar as tasks

**Arquivo a criar:** `08-05a-printstring-par-sufixo.c`
**Conceitos:** a thread criadora não espera suas tasks.

## Problema

Igual ao 08-04b, mas, **depois** de criar as duas tasks (ainda dentro do `single`, fora das tasks), a thread criadora imprime `is fun to watch `.

## Saídas possíveis

```
A is fun to watch race car
A is fun to watch car race
A race is fun to watch car
A car is fun to watch race
A car race is fun to watch
A race car is fun to watch
```

## Para refletir

- Por que `is fun to watch` pode aparecer antes, no meio ou depois das tasks?
- Como garantir que ele venha sempre por último? (Resposta no 08-05b.)

## Compilação

```
gcc 08-05a-printstring-par-sufixo.c -o 08-05a-printstring-par-sufixo -fopenmp
```
