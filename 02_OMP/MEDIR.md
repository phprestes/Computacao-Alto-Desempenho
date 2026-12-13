# medir.py

Mede speedup de qualquer exercício OpenMP. Cada programa em C mede só o trecho de processamento (sem leitura da entrada nem impressão) e imprime `TEMPO=<segundos>` no **stderr**; o `medir.py` lê esse valor.

## Convenção da pasta do exercício

| Arquivo | Papel |
|---|---|
| `sequencial.c` | versão sequencial, lê entrada do `stdin`, imprime `TEMPO=` (compilada sem `-fopenmp`) |
| `paralelo.c` | versão OpenMP, lê entrada do `stdin`, imprime `TEMPO=` (compilada com `-fopenmp`) |
| `gerar.py` | gerador, chamado como `python3 gerar.py N ARQUIVO_SAIDA` |

Nomes diferentes: `--seq`, `--par`, `--gerador`.

## Uso via Makefile (raiz)

```bash
make EX=Retangulos                         # padrão: n=1e5,1e6,1e7  threads=1,2,4,8,16  reps=5  --plot
make EX=Retangulos N=1e6,2e7 T=1,8 R=3     # sobrescreve o padrão
make EX=Retangulos OUT=resultados/teste    # pasta de saída (relativa ao exercício; padrão: resultados)
make verificar EX=Retangulos               # confere saída seq == par (--print)
make EX=Retangulos EXTRA=--regerar         # flags extras repassadas ao medir.py
```

Os binários `sequencial`/`paralelo` são apagados ao fim de toda execução (inclusive em erro ou Ctrl+C).

## Uso direto

```bash
cd Retangulos
python3 ../medir.py -n 1e5,1e6,1e7 -t 1,2,4,8,16 -r 5 --plot
python3 ../medir.py -n 1e6 --verificar --print-arg=--print   # confere se saída seq == par
```

Saídas:
- `casos/entrada_N.txt` — entradas geradas (reutilizadas; `--regerar` força)
- `resultados/medidas.csv` (pasta muda com `--saida` / `OUT=`) — mediana seq/par, speedup, eficiência
- `resultados/speedup.png` — tempo × n e speedup × n (uma linha por nº de threads)

## Modelo de medição em C

```c
// sequencial.c (sem OpenMP)
#include <time.h>
struct timespec inicio, fim;
clock_gettime(CLOCK_MONOTONIC, &inicio);
/* processamento */
clock_gettime(CLOCK_MONOTONIC, &fim);
fprintf(stderr, "TEMPO=%.6f\n",
        (fim.tv_sec - inicio.tv_sec) + (fim.tv_nsec - inicio.tv_nsec) / 1e9);

// paralelo.c
double inicio = omp_get_wtime();
/* processamento */
fprintf(stderr, "TEMPO=%.6f\n", omp_get_wtime() - inicio);
```
