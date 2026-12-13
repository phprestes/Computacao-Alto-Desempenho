# Exercício 08-07 — Ambiente de dados das tasks

**Arquivo a criar:** `08-07-task-data-environment.c`
**Conceitos:** criação de tasks em laço, `firstprivate` em task, `shared`, `single nowait`, `critical` nomeada.

## Problema

Gere uma task para cada valor `current = 0, 1, ..., tam-1`. Cada task imprime qual thread a executa e seu valor de `current`; se `current` for **par**, incrementa um contador compartilhado `retorno`. No final, imprima quantos pares foram contados.

## Entrada

```
./08-07-task-data-environment <tam>
```
Argumentos errados: `Wrong arguments. Please use binary <amount_of_elements>` e encerre.

## Requisitos

1. `T = 8` threads.
2. `current` (iniciado em 0) deve ser **cópia inicializada** por thread na região paralela; `retorno` (iniciado em 0) é **compartilhado**.
3. Uma única thread (com `single` **sem barreira implícita** no final) imprime
   `Thread <id> executando a região single para tamanho <tam>` e, num laço `while (current < tam)`, cria uma task por valor e depois incrementa `current`.
4. Cada task deve capturar o valor de `current` **no momento da criação**, imprimir
   `Thread <id> executando a task <current>` e, se par, incrementar `retorno` numa região crítica nomeada.
5. Fora da região paralela imprima:
   ```
   Thread <id> fora da região paralela; retorno <retorno>
   ```

## Validação

`retorno` = ⌈tam / 2⌉. Ex.: `tam = 10` → `retorno 5`; `tam = 7` → `retorno 4`.

## Para refletir

- O que acontece se a task não capturar `current` como `firstprivate`?
- Se o `single` tem `nowait`, o que garante que todas as tasks terminem antes do `printf` final?
- Por que o incremento de `retorno` precisa de proteção?

## Compilação

```
gcc 08-07-task-data-environment.c -o 08-07-task-data-environment -fopenmp
```
