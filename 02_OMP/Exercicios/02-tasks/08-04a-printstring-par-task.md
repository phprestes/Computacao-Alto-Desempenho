# Exercício 08-04a — "race" e "car" como tasks

**Arquivo a criar:** `08-04a-printstring-par-task.c`
**Conceitos:** diretiva `task`, padrão *parallel + single + task*.

## Problema

Região paralela com 2 threads. Uma única thread (via `single`) **cria duas tasks**: uma que imprime `race ` e outra que imprime `car `. As tasks podem ser executadas por qualquer thread da equipe. A quebra de linha fica fora da região paralela.

## Saídas possíveis

```
race car
car race
```

## Para refletir

- Por que agora a ordem **não** é garantida?
- Por que as tasks são criadas dentro de um `single`? O que aconteceria sem ele?
- Onde é garantido que as tasks terminaram antes do `\n`?

## Compilação

```
gcc 08-04a-printstring-par-task.c -o 08-04a-printstring-par-task -fopenmp
```
