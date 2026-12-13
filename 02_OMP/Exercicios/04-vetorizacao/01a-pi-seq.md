# Exercício 01a — Cálculo de π por integração numérica (sequencial)

**Arquivo a criar:** `01a-pi-seq.c`
**Conceitos:** regra do ponto médio, autovetorização do compilador, flags de otimização.

## Problema

Aproxime π usando a integral

$$\pi = \int_0^1 \frac{4}{1+x^2}\,dx$$

pela **regra do ponto médio**: divida `[0, 1]` em `num_passos` retângulos de largura `passo = 1/num_passos`; avalie a função no ponto médio de cada retângulo, some tudo e multiplique pela largura.

## Requisitos

1. `num_passos = 1000000000` (10⁹), global, tipo `long long`. `passo` global `double`.
2. Um único laço acumulando a soma em `double`.
3. Imprima:
   ```
   O valor de PI é: <pi com 6 casas>
   ```

## Saída esperada

```
O valor de PI é: 3.141593
```

## Experimento de compilação

Compile de cada forma, meça com `time` e compare:

```
gcc 01a-pi-seq.c -o 01a-pi-seq
gcc -O3 -fopt-info-vec-optimized 01a-pi-seq.c -o 01a-pi-seq
gcc -O3 -fopt-info-vec-optimized -ffast-math 01a-pi-seq.c -o 01a-pi-seq
gcc -Ofast 01a-pi-seq.c -o 01a-pi-seq
```

- `-fopt-info-vec-optimized` informa quais laços foram vetorizados; `-fopt-info-vec-missed` informa os que não foram.
- Com `-O3` sozinho o laço é vetorizado? E com `-ffast-math`? Por que a redução em ponto flutuante impede a vetorização sem essa flag?
