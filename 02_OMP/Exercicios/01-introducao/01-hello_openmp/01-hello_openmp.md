# Exercício 01 — Hello World com OpenMP

**Arquivo a criar:** `01-hello_openmp.c`
**Conceitos:** região paralela, `num_threads`, variáveis `private`, `reduction`, funções de consulta do runtime.

## Problema

Escreva um programa que mostre a diferença entre a região **sequencial** e a região **paralela** de um programa OpenMP, consultando o identificador da thread e o número de threads em cada ponto.

## Requisitos

1. Defina uma constante `T = 4` (número de threads da região paralela).
2. Declare três inteiros: número da thread, número de threads e uma variável `soma` iniciada em 0.
3. **Antes** da região paralela, obtenha o número da thread e o total de threads e imprima:
   ```
   Hello-world da thread mestre  (região sequencial): <tid>. Num_threads=<n>.
   ```
4. Abra uma região paralela com `T` threads em que:
   - as variáveis de número da thread e de total de threads sejam **privadas** de cada thread;
   - `soma` seja combinada no final por uma **redução de soma**.
   - Dentro dela, cada thread consulta seu id e o total de threads, atribui **seu próprio id** a `soma` e imprime:
     ```
     Hello-world da thread <tid> na região paralela, Num_threads aqui: <n>
     ```
5. **Depois** da região paralela, consulte de novo id e total de threads e imprima:
   ```
   Região sequencial: thread_num = <tid>, Num_threads = <n> e soma=<soma>
   ```

## Saída esperada (ordem das linhas paralelas varia)

```
Hello-world da thread mestre  (região sequencial): 0. Num_threads=1.
Hello-world da thread 2 na região paralela, Num_threads aqui: 4
Hello-world da thread 0 na região paralela, Num_threads aqui: 4
Hello-world da thread 3 na região paralela, Num_threads aqui: 4
Hello-world da thread 1 na região paralela, Num_threads aqui: 4
Região sequencial: thread_num = 0, Num_threads = 1 e soma=6
```

## Para refletir

- Por que `soma` vale 6 no final? (0+1+2+3)
- O que aconteceria se `soma` fosse apenas `shared`, sem redução?
- Por que a ordem das mensagens paralelas muda entre execuções?

## Compilação

```
gcc 01-hello_openmp.c -o 01-hello_openmp -fopenmp
```
