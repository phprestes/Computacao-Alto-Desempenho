# Exercício 02-03a — Soma paralela com redução

**Arquivo a criar:** `02-03a-soma_elementos_vetor_par_reduction_args.c`
**Conceitos:** cláusula `reduction`, `num_threads`, comparação de desempenho.

## Problema

Mesmo problema dos exercícios 02-01a e 02-02, mas agora sem região crítica: use a cláusula de **redução de soma** do OpenMP para que cada thread acumule uma soma parcial privada, combinadas automaticamente no final.

## Requisitos

1. Entrada, validação de argumentos, geração do vetor e formato de saída idênticos ao 02-01a.
2. Paralelize o laço com um `for` paralelo usando **4 threads**, índice privado e **redução `+`** sobre a soma (`long int`).
3. Meça o tempo só do laço.

## Validação

`10 10` → `61`, `5 2` → `23`, `100000000 1` → `450029111`.

## Para refletir

- Monte uma tabela de tempos: sequencial × critical × reduction para 10⁸ elementos.
- Qual o speedup da versão com redução sobre a sequencial? Está perto de 4? Por quê (ou por que não)?

### Respostas

Tempos para `100000000 1` (média de 3 execuções, 16 núcleos lógicos, `gcc -fopenmp` sem otimização):

| Versão              | Tempo (s) | Speedup vs. sequencial |
|---------------------|-----------|------------------------|
| sequencial          | 0,190     | 1,00×                  |
| critical            | 19,23     | 0,01×                  |
| reduction (4 thr.)  | 0,062     | ~3,1×                  |

- **Speedup ≈ 3,1×**, abaixo do ideal de 4. Motivos:
  - **Limite de banda de memória:** o laço faz 1 soma por inteiro lido (baixa intensidade aritmética). O vetor tem 400 MB, não cabe em cache; as 4 threads disputam o mesmo barramento de memória, que satura antes da CPU.
  - **Overhead do OpenMP:** criação/ativação do time de threads, divisão das iterações e combinação final das somas parciais + barreira implícita no fim do `parallel for`.
  - **Frequência/turbo:** com mais núcleos ativos o clock por núcleo tende a cair.
  - Lei de Amdahl pesa pouco aqui (a parte medida é quase toda paralela) — o gargalo é hardware, não código serial.
- Diferente do `critical`, a redução sincroniza **uma vez por thread** (no final), não uma vez por iteração, por isso escala.

## Compilação

```
gcc 02-03a-soma_elementos_vetor_par_reduction_args.c -o 02-03a-soma_elementos_vetor_par_reduction_args -fopenmp
```
