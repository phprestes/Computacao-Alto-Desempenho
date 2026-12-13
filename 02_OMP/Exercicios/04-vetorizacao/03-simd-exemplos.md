# Exercício 03 — Funções vetorizáveis com `declare simd`

**Arquivo a criar:** `03-simd-exemplos.c`
**Conceitos:** `declare simd` (`inbranch`/`notinbranch`, `simdlen`), `aligned`, `linear`, `parallel for simd`.

## Problema

Três vetores `double` `a`, `b`, `c` de tamanho `N = 50000000`. Inicialize `b` e `c` com 1.0 e calcule, para os **índices pares** (`i` de 0 a N−1, passo 2):

```
t1 = func1(b[i], c[i])     (apenas se i for par — condição sempre verdadeira aqui)
t2 = func2(b[i], c[i])
a[i] = t1 * t2
```

com

- `func1(x, y) = x^(10·y)`
- `func2(x, y) = 2 · x^(10·y)`

## Requisitos

1. Aloque os três vetores dinamicamente; se alguma alocação falhar, imprima `Nao alocou vetor <nome> corretamente!` e encerre.
2. Declare `func1` como versão SIMD **chamada dentro de condicional** (`inbranch`) e `func2` como **fora de condicional** (`notinbranch`), ambas com largura de vetor = `32/sizeof(double)` (4 doubles = 256 bits, AVX).
3. Meça com `omp_get_wtime()` a inicialização + o laço de cálculo.
4. Imprima:
   ```
   Tempo de resposta = <tempo 5 casas>
   O valor de i apos loop eh <i>
   a[N-3]=...
   a[N-2]=...
   a[N-1]=...
   ```
5. Libere a memória.

## Variantes a testar

Para o laço de inicialização:
- sem diretiva; `simd`; `parallel for`; `parallel for simd`; `parallel for simd` com `simdlen` e `aligned(b, c: 32)`.

Para o laço de cálculo:
- `simd` com `private(t1,t2)`, `linear(i:2)`, `simdlen`, `aligned`;
- `parallel for`;
- `parallel for simd` com e sem `simdlen`/`aligned`.

## Validação

- `i` após o laço: `50000000`.
- `a[N-2] = 2.000` (1^10 · 2·1^10). `a[N-3]` e `a[N-1]` são índices ímpares, **nunca escritos** — valor indefinido (costuma ser 0).

## Para refletir

- Diferença entre `inbranch` e `notinbranch`: que máscara o compilador precisa gerar?
- O que `linear(i:2)` informa ao compilador?
- `aligned(...: 32)` é seguro com `malloc` comum? O que usar para garantir alinhamento (`aligned_alloc`, `posix_memalign`)?

## Compilação

```
gcc -fopenmp 03-simd-exemplos.c -o 03-simd-exemplos -lm
gcc -O3 -fopt-info-vec-optimized -fopenmp 03-simd-exemplos.c -o 03-simd-exemplos -lm
gcc -O3 -fopt-info-vec-optimized -ffast-math -fopenmp 03-simd-exemplos.c -o 03-simd-exemplos -lm
```
