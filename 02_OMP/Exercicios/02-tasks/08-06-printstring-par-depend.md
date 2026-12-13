# Exercício 08-06 — Ordem entre tasks com `depend`

**Arquivo a criar:** `08-06-printstring-par-depend.c`
**Conceitos:** cláusula `depend(in/out)`.

## Problema

Igual ao 08-04b (`A ` seguido de duas tasks `race ` e `car `), mas agora a saída deve ser **sempre** `A race car`.

Não use `taskwait` nem coloque tudo em uma única task. Declare uma variável inteira `x` antes da região paralela e use-a como "token" de **dependência** entre as tasks: a task `race` **produz** `x`, a task `car` **consome** `x`.

## Saída (única possível)

```
A race car
```

## Para refletir

- Qual tipo de dependência (`in`, `out`, `inout`) usar em cada task e por quê?
- `x` precisa ser lida ou escrita de verdade dentro das tasks?
- Se houvesse uma terceira task com `depend(in: x)`, ela poderia rodar em paralelo com `car`?

## Compilação

```
gcc 08-06-printstring-par-depend.c -o 08-06-printstring-par-depend -fopenmp
```
