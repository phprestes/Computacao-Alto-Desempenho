# Exercício 02-02 — Soma paralela com região crítica

**Arquivo a criar:** `02-02-soma_elementos_vetor_par_critical.c`
**Conceitos:** `parallel for`, variável compartilhada, `critical` nomeada, custo de sincronização.

## Problema

Mesmo problema do exercício 02-01a (mesma entrada, mesma geração do vetor, mesma saída), mas agora o laço da soma deve ser **dividido entre threads**.

A variável acumuladora é **compartilhada** por todas as threads. Para evitar condição de corrida, cada atualização da soma deve ser protegida por uma **região crítica nomeada** (ex.: nome `rc_soma`).

## Requisitos

1. Entrada, validação de argumentos, geração do vetor e formato de saída idênticos ao 02-01a.
2. Paralelize o laço de soma com um `for` paralelo; índice do laço privado, soma compartilhada.
3. Proteja **cada** incremento da soma com `critical`.
4. Meça o tempo só do laço paralelo.

## Validação

Resultado deve ser igual à versão sequencial (`10 10` → `61`, `100000000 1` → `450029111`).

## Para refletir

- Compare o tempo com a versão sequencial para 100 milhões de elementos. Por que a versão "paralela" fica **mais lenta**?
- Quantas vezes a região crítica é executada?
- Remova o `critical` e rode várias vezes: o resultado continua correto?

### Respostas

Medições (16 núcleos lógicos, `gcc -fopenmp` sem otimização, `100000000 1`, 3 execuções):

| Versão         | Tempo (s)   |
|----------------|-------------|
| sequencial     | ~0,19       |
| critical       | ~19,2       |

- **Por que fica mais lenta (~100×)?** O corpo do laço é só uma soma, e toda ela está dentro do `critical`. Na prática as threads executam em fila, uma de cada vez — não há trabalho paralelo de verdade. Além disso, cada entrada/saída da região crítica custa um lock/unlock (operações atômicas, barreiras de memória) e a disputa entre 16 threads pelo mesmo lock gera contenção e *cache line bouncing* da variável `soma` entre núcleos. O custo de sincronização é ordens de grandeza maior que o próprio `soma += vetor[i]`.
- **Quantas vezes a região crítica executa?** Uma vez por iteração: `n` vezes no total (10⁸ para `100000000`), independente do número de threads.
- **Sem `critical` o resultado é correto?** Não. `soma += vetor[i]` é ler–somar–escrever, não atômico; threads sobrescrevem atualizações umas das outras (condição de corrida). Resultados obtidos com `100000000 1`: 49447580, 45144360, 45022147, 46900176, 59947232 — todos diferentes e muito abaixo de 450029111. Até com `10 10` saiu 41, 46, 52 em vez de 61.

## Compilação

```
gcc 02-02-soma_elementos_vetor_par_critical.c -o 02-02-soma_elementos_vetor_par_critical -fopenmp
```
