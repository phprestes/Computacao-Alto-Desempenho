# Exercício 03-02 — Números perfeitos (paralelo) e escalonamento

**Arquivo a criar:** `03-02-num_perfeitos_par.c`
**Conceitos:** `parallel for`, variáveis privadas em laços aninhados, cláusula `schedule`, balanceamento de carga.

## Problema

Paralelize o exercício 03-01. Mesma entrada, mesma saída, mesma validação — mas o laço **externo** (sobre os candidatos) deve ser distribuído entre **4 threads** (constante `T`).

## Requisitos

1. Paralelize apenas o laço externo.
2. Decida quais variáveis precisam ser **privadas** (índices dos dois laços e o acumulador de divisores). Pense no que aconteceria se o acumulador fosse compartilhado.
3. Mantenha a medição de tempo englobando todo o laço paralelo.
4. A ordem de impressão dos perfeitos pode mudar — aceitável.

## Experimento de escalonamento

O custo de cada iteração cresce com `i` (candidatos maiores têm laço interno maior), logo a divisão padrão em blocos iguais fica **desbalanceada**. Rode com `num = 100000` e compare o tempo usando:

- escalonamento padrão (sem `schedule`);
- `schedule(dynamic, 1)`;
- `schedule(guided, 250)`.

Anote tempos e explique qual balanceia melhor e por quê.

## Compilação

```
gcc 03-02-num_perfeitos_par.c -o 03-02-num_perfeitos_par -fopenmp
```
