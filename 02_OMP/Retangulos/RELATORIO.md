# Relatório — Retângulos com OpenMP

Comparação de desempenho entre as abordagens paralelas do exercício (perímetro, área e diagonal de N retângulos), incluindo o `paralelo.c` do aluno e sua versão refatorada.

## 1. Ambiente

| Item | Valor |
|---|---|
| CPU | AMD Ryzen 7 5700U — 8 núcleos / 16 threads (SMT), notebook |
| Cache | L2 512 KiB por núcleo, L3 8 MiB (2 × 4 MiB) |
| Compilador | gcc 14.2.0 (Debian), `-fopenmp`, `-lm` |
| SO | Linux 6.12 |
| Banda de memória medida | ~16 GB/s com 1 thread; **não aumenta com mais threads** (12–16 GB/s de 1 a 16 threads) |

## 2. Variantes comparadas

Todas estão em `variantes/`. Nenhuma imprime nada dentro da região medida.

| Variante | Estrutura | Pré-toque¹ |
|---|---|---|
| `only_simd` | `parallel` + `single` + 3 `task` (uma por função); cada função com `simd` | não |
| `for_simd` | igual, mas cada função com `parallel for simd` (paralelismo aninhado, `max_active_levels(2)`) | não |
| `only_for` | igual, com `parallel for` aninhado | não |
| `blocos` | `parallel` + `for` sobre blocos de 16384 elementos; cada bloco gera 3 `task`, cada uma com `simd` | sim |
| `usuario` | `paralelo.c` original: `parallel` + 3 funções com `for simd` órfão (`nowait` nas duas primeiras) | não |
| `usuario_pretoque` | `usuario` + laço de pré-toque antes de iniciar o cronômetro | sim |
| `usuario_refatorado` | **`paralelo.c` atual** (seção 7): laço único `parallel for simd` chamando as 3 funções por elemento | sim |

¹ Pré-toque: zerar os vetores de saída (`perimetro`, `area`, `diagonal`) antes do cronômetro. Isso cria o pool de threads e faz o kernel mapear as páginas fora da região medida. O `sequencial.c` atual também faz pré-toque (`memset`).

## 3. Metodologia

- Teste **intercalado** (`variantes/intercalado.py`): em cada rodada, executa sequencial e todas as variantes × threads em sequência (round-robin), e repete isso 7–9 vezes. Relata a mediana.
- Motivo: em rodadas separadas (`variantes/A_O2`, `variantes/B_O3`), o mesmo sequencial variou de **52 a 92 ms** para n=1e7, por throttling térmico e frequência variável do notebook. Intercalar faz o ruído afetar todas as variantes por igual.
- A linha de base é o `sequencial.c` atual (com pré-toque). Variantes sem pré-toque ficam em desvantagem — e isso é intencional: mostra o custo real dos page faults.
- n = 1e5 foi descartado: tempos de 0,1–1 ms ficam dominados por ruído (o sequencial oscilou entre 0,9 e 2,4 ms).

## 4. Resultados

Tempo mediano da região paralela em ms (speedup vs. sequencial entre parênteses). Negrito = melhor da linha.

### n = 10.000.000, `-O3` (sequencial = 37,8 ms)

| Variante | 1 thr | 2 thr | 4 thr | 8 thr | 16 thr |
|---|---|---|---|---|---|
| only_simd | 47,7 (0,79) | **45,6 (0,83)** | 54,2 (0,70) | 55,1 (0,69) | 66,2 (0,57) |
| for_simd | **48,7 (0,78)** | 57,5 (0,66) | 82,8 (0,46) | 85,2 (0,44) | 103,1 (0,37) |
| only_for | **50,0 (0,76)** | 57,9 (0,65) | 81,0 (0,47) | 85,3 (0,44) | 102,2 (0,37) |
| **blocos** | **30,6 (1,23)** | 31,2 (1,21) | 35,3 (1,07) | 32,9 (1,15) | 49,0 (0,77) |
| usuario (`paralelo.c`) | **47,6 (0,79)** | 49,9 (0,76) | 61,3 (0,62) | 75,1 (0,50) | 95,7 (0,39) |
| usuario_pretoque | 38,5 (0,98) | **38,3 (0,99)** | 42,4 (0,89) | 39,5 (0,96) | 49,5 (0,76) |

### n = 10.000.000, `-O2` (sequencial = 40,0 ms)

| Variante | 1 thr | 2 thr | 4 thr | 8 thr | 16 thr |
|---|---|---|---|---|---|
| only_simd | 47,6 (0,84) | **42,7 (0,94)** | 50,8 (0,79) | 50,9 (0,79) | 62,3 (0,64) |
| for_simd | **45,5 (0,88)** | 53,7 (0,75) | 74,3 (0,54) | 80,7 (0,50) | 100,6 (0,40) |
| only_for | 59,9 (0,67) | **53,4 (0,75)** | 76,1 (0,53) | 78,8 (0,51) | 98,2 (0,41) |
| **blocos** | **27,6 (1,45)** | 28,6 (1,40) | 30,4 (1,32) | 30,7 (1,30) | 44,1 (0,91) |
| usuario (`paralelo.c`) | 46,6 (0,86) | **44,2 (0,91)** | 55,9 (0,72) | 76,8 (0,52) | 95,9 (0,42) |
| usuario_pretoque | **35,9 (1,11)** | 38,1 (1,05) | 36,5 (1,10) | 37,6 (1,06) | 41,9 (0,95) |

### n = 1.000.000, `-O3` (sequencial = 2,93 ms)

| Variante | 1 thr | 2 thr | 4 thr | 8 thr | 16 thr |
|---|---|---|---|---|---|
| only_simd | 5,92 | **5,32** | 6,65 | 6,15 | 7,22 |
| for_simd | **5,95** | 6,41 | 9,47 | 11,93 | 26,94 |
| only_for | **5,74** | 6,48 | 9,22 | 13,38 | 23,41 |
| **blocos** | **2,46 (1,19)** | 2,75 | 3,14 | 3,34 | 11,05 |
| usuario (`paralelo.c`) | **6,10** | 7,02 | 7,72 | 11,26 | 21,25 |
| usuario_pretoque | **3,09 (0,95)** | 3,21 | 3,38 | 3,51 | 10,16 |

### Ranking (n=1e7, melhor configuração de cada)

1. **blocos** — 27,6 ms
2. usuario_pretoque — 35,9 ms (+30%)
3. sequencial — 37,8–40,0 ms
4. only_simd — 42,7 ms
5. usuario (`paralelo.c` original) — 44,2 ms (+60% vs. blocos)
6. for_simd / only_for — 45–53 ms com 1–2 threads; ~100 ms com 16

## 5. Análise

### 5.1 O problema é limitado pela banda de memória

Cada retângulo exige ler 8 bytes e escrever 16 bytes, para 1–2 operações aritméticas. A banda medida (~16 GB/s) **já é saturada por uma única thread** e não cresce com mais threads. Por isso nenhuma variante passa de ~1,5x: mais threads só disputam o mesmo barramento.

O que acelera é **mover menos bytes**, não usar mais núcleos.

### 5.2 Por que `blocos` é o mais rápido

| Abordagem | Passadas por `base`/`altura` | Tráfego aproximado por elemento |
|---|---|---|
| sequencial, `usuario`, `only_*`, `for_simd` | 3 (uma por função, sobre o vetor inteiro) | 3 × 8 B lidos + 16 B escritos |
| `blocos` | 1 da memória + 2 do cache L2 | 8 B lidos + 16 B escritos |

Um bloco de 16384 elementos (128 KiB de `base`+`altura`) cabe na L2. As 3 tasks do bloco reusam esses dados no cache. Nas outras variantes, cada função varre 80 MB inteiros; quando a próxima começa, o início do vetor já saiu do cache. Isso explica a diferença de ~25–30% entre `blocos` e `usuario_pretoque`, mesmo os dois tendo pré-toque e divisão estática.

`usuario_pretoque` ≈ sequencial (0,95–1,1x): mesmo padrão de acesso (3 passadas), mesma banda, logo mesmo tempo.

### 5.3 Page faults: o maior custo isolado

`malloc` só reserva endereços. A primeira escrita em cada página de 4 KiB gera um page fault, e o kernel zera a página. Para n=1e7 são ~160 MB de saída (~40 mil páginas).

- `usuario` → `usuario_pretoque`: 47,6 → 38,5 ms com 1 thread; 95,7 → 49,5 ms com 16 threads.
- Com várias threads o custo cresce: os page faults disputam o mesmo lock de memória do processo no kernel (`mmap_lock`), e passam a ser praticamente serializados. Por isso `usuario` piora de 47 para 96 ms indo de 1 para 16 threads.

### 5.4 Tasks + `parallel for` aninhado (`for_simd`, `only_for`)

`max_active_levels(2)` faz cada uma das 3 tasks abrir seu próprio time de T threads. Com T=16, são 48 threads em 16 CPUs lógicas (oversubscription). As threads externas ficam em espera ativa na `taskwait`, roubando CPU das internas. Resultado: pior tempo em qualquer T ≥ 4 (~100 ms com 16).

### 5.5 Três tasks inteiras (`only_simd`)

Só existem 3 unidades de trabalho, então no máximo 3 threads trabalham e o resto fica ocioso. A diagonal (escreve `double`, calcula `sqrt`) é a mais pesada e define o tempo total. O melhor resultado aparece com T=2.

### 5.6 16 threads é sempre pior

- As 16 threads lógicas são 8 núcleos com SMT: dois hyperthreads dividem L1/L2 e unidades de execução, sem ganho em código limitado por memória.
- Com todas as CPUs ocupadas, qualquer processo do sistema atrasa uma thread, e a barreira implícita espera a mais lenta.
- Em notebook, mais núcleos ativos reduzem o clock (limite térmico e de energia).

### 5.7 `-O2` × `-O3`

No `-O2`, o gcc 14 não vetoriza os laços do sequencial: os ponteiros globais podem apontar para a mesma memória (aliasing), e o modelo de custo "very-cheap" não gera a checagem em tempo de execução. `#pragma omp simd` força a vetorização nas versões paralelas. No `-O3` ambos vetorizam. Em código limitado por memória, a diferença é pequena (40,0 vs. 37,8 ms no sequencial).

## 6. Avaliação do `paralelo.c` original (antes da refatoração)

**Correção:** a saída é idêntica à do sequencial (md5 igual para n=1e5).

**Desempenho:** ~15% mais lento que o sequencial com 1–2 threads, e 2,5x mais lento com 16. O código em si é bom: `for` órfão dentro de um único `parallel`, sem aninhamento, com `nowait`. O custo vem de fora do cálculo:

1. **Page faults dentro da região medida** — principal causa. Com pré-toque, cai de 47,6 para 38,5 ms (1 thr) e de 95,7 para 49,5 ms (16 thr).
2. **Três passadas pela memória** — limite estrutural; o pré-toque sozinho empata com o sequencial, mas não o supera.

**Problemas além do desempenho:**

- **Falta a diretiva `task`**, obrigatória pelo enunciado ("use obrigatoriamente as diretivas do OMP parallel, for, task e simd"). O arquivo usa só `parallel`, `for` e `simd`.
- **`TEMPO_CALCULO_SEGUNDOS=` não é reconhecido pelo `medir.py`**, que procura `TEMPO=`. O `make` falha com "paralelo não imprimiu TEMPO=<segundos> no stderr". As medições deste relatório usaram uma cópia com a linha ajustada (`variantes/usuario.c`).

**Sugestões, em ordem de impacto:**

1. Adicionar pré-toque antes do cronômetro (ex.: `#pragma omp parallel for simd schedule(static)` zerando as saídas). Ganho de ~20% com 1 thread e ~2x com 16.
2. Processar em blocos que caibam na L2, calculando as três medidas enquanto `base`/`altura` estão no cache. Isso também resolve o requisito de `task` (é a abordagem `blocos`). Mais ~25%.
3. Voltar a imprimir `TEMPO=`.
4. Usar T ≤ 8 (núcleos físicos).

## 7. Versão refatorada (`paralelo.c` atual)

Mantém as três funções e as diretivas `parallel`, `for`, `task` e `simd`, sem blocagem manual.

| Mudança | Por quê |
|---|---|
| Funções passam a calcular **um elemento** (`ret_perimetro(i)`), com `#pragma omp declare simd linear(i:1)` | permite chamar as três no mesmo laço sem perder a vetorização |
| **Um único** `#pragma omp parallel for simd schedule(static)` chama as três funções | `base`/`altura` são lidos da memória **uma vez** (8 B/elemento em vez de 24 B), sem precisar de blocos: a fusão dos laços faz o reuso direto no registrador |
| Pré-toque fora do cronômetro com `parallel` + `single` + 3 `task` (um `memset` por vetor) | tira os page faults da medição e cria o pool de threads; as tasks inicializam os três vetores em paralelo |
| `pow(x, 2)` → `x * x` em `double` | mais legível; o gcc já otimizava, sem efeito no tempo |
| `TEMPO=` no stderr | compatível com `medir.py` |

Saída idêntica à do sequencial (md5 igual para n=1e6 com 1, 4 e 16 threads). O gcc vetoriza o laço fundido em `-O2` e `-O3`.

### Resultados (teste intercalado, mediana de 9–11 rodadas)

**n = 1e7, `-O3`** (sequencial = 37,7 ms)

| Variante | 1 thr | 2 thr | 4 thr | 8 thr | 16 thr |
|---|---|---|---|---|---|
| usuario (original) | 47,9 | 45,5 | 56,7 | 76,7 | 94,1 |
| usuario_pretoque | 39,7 | 39,5 | 42,0 | 40,9 | 48,4 |
| blocos | 29,7 | 31,2 | 31,7 | 33,3 | 44,8 |
| **refatorado** | **29,2 (1,29x)** | **29,2 (1,29x)** | **30,5** | **32,6** | **37,5** |

**n = 1e7, `-O2`** (sequencial = 41,7 ms)

| Variante | 1 thr | 2 thr | 4 thr | 8 thr | 16 thr |
|---|---|---|---|---|---|
| usuario (original) | 50,8 | 51,6 | 63,5 | 76,3 | 94,6 |
| usuario_pretoque | 37,4 | 40,9 | 40,0 | 42,3 | 53,1 |
| blocos | 31,7 | 31,9 | 31,8 | 33,4 | 50,6 |
| **refatorado** | **27,6 (1,51x)** | **30,0** | **31,5** | **32,6** | **35,4** |

**n = 1e6, `-O3`** (sequencial = 3,22 ms)

| Variante | 1 thr | 2 thr | 4 thr | 8 thr | 16 thr |
|---|---|---|---|---|---|
| usuario (original) | 6,73 | 5,77 | 7,25 | 11,41 | 27,17 |
| usuario_pretoque | 3,10 | 3,16 | 3,62 | 3,46 | 12,31 |
| blocos | 2,55 | 2,73 | 3,13 | 3,44 | 11,41 |
| **refatorado** | **2,43** | **2,16 (1,49x)** | **2,25** | **2,19** | **4,34** |

- Contra o original: **1,6x mais rápido** com 1–2 threads e **2,5x** com 16 threads (n=1e7).
- Iguala ou supera `blocos` em todos os casos, sem blocagem manual e sem tasks na região quente.
- É a versão que menos degrada com 16 threads: não há criação de tasks nem fila de tasks para disputar.
- O teto continua sendo a banda de memória (~16 GB/s): speedup com threads permanece baixo (seção 5.1).

Possível ganho extra, não aplicado: *stores* não-temporais (evitam ler do DRAM as linhas de cache de saída antes de escrevê-las, ~40% menos tráfego). O gcc aceita a cláusula `nontemporal` mas não a implementa, então exigiria intrínsecos (`_mm_stream_*`), o que foge do escopo do exercício.

## 8. Por que zerar a memória alocada acelera a medição

`malloc` **não entrega memória física**, só endereços. O Linux usa alocação sob demanda (*demand paging*):

1. `malloc` de blocos grandes (> 128 KiB) vira um `mmap` anônimo. O kernel só reserva uma faixa de endereços virtuais. Nenhuma página física é alocada — por isso `malloc` de 160 MB leva microssegundos.
2. Na **primeira escrita** em cada página, a CPU não encontra tradução na tabela de páginas e gera um **page fault**.
3. O kernel então: reserva uma página física, **zera essa página** (obrigatório por segurança, para não vazar dados de outro processo), atualiza a tabela de páginas e volta ao programa.
4. Acessos seguintes à mesma página são normais, sem intervenção do kernel.

Medição nesta máquina, com 160 MB (`variantes/pagefault.c`):

| Operação | Tempo | Page faults |
|---|---|---|
| `malloc(160 MB)` | 0,02 ms | 2 |
| 1ª escrita (`memset`) | **~32 ms** | 591 |
| 2ª escrita (`memset`) | ~15 ms | 0 |

A primeira escrita custa o dobro: além de escrever, o kernel zera cada página antes. (Há só 591 faults porque o sistema usa *Transparent Huge Pages* em modo `always`: páginas de 2 MB em vez de 4 KiB. Com páginas de 4 KiB seriam ~40 mil faults, ainda mais caros.)

Com várias threads fica pior: os page faults de um processo disputam o mesmo lock de memória no kernel (`mmap_lock` / lock da tabela de páginas), então quase não paralelizam. Por isso o `paralelo.c` original piorava de 48 para 94 ms indo de 1 para 16 threads.

**Isso não é ganho real para o programa inteiro.** O pré-toque só move o custo para fora do cronômetro — o tempo total do executável é o mesmo. É uma escolha de **metodologia**: medir só o cálculo, não o custo do sistema operacional de entregar memória. Por isso o sequencial também precisa fazer o pré-toque; senão a comparação favorece um lado. O ganho seria real se os vetores fossem reutilizados várias vezes (ex.: laço iterativo), pagando o page fault uma única vez.

`calloc` não resolve: para blocos grandes, ele sabe que o `mmap` já devolve páginas zeradas (virtualmente) e não escreve nada. As páginas continuam não mapeadas até o primeiro uso.

## 9. Conclusão

- A melhor abordagem é o `paralelo.c` refatorado (laço único fundido): **1,51x** sobre o sequencial `-O2` e **1,29x** sobre o `-O3`, empatando ou superando `blocos`. O ganho vem de **ler `base`/`altura` uma vez só**, não de paralelismo de threads.
- Speedup com threads é praticamente nulo nesta máquina, porque uma thread já satura a banda de memória. Seria possível observar escalabilidade com mais cálculo por elemento, ou em uma máquina com mais canais de memória.
- Page faults na região medida distorcem bastante as medições. Qualquer comparação precisa pré-tocar a memória de saída nas duas versões, ou em nenhuma.

## 10. Reprodução

```bash
cd Retangulos
# teste intercalado (tabelas da seção 4 e 7)
python3 variantes/intercalado.py 1e7 7 "-O3"
python3 variantes/intercalado.py 1e7 7 "-O2"
python3 variantes/intercalado.py 1e6 9 "-O3"
python3 variantes/intercalado.py 1e7 9 "-O3" usuario,usuario_pretoque,blocos,usuario_refatorado
# custo do page fault (seção 8)
gcc -O2 variantes/pagefault.c -o pf && ./pf && rm pf
# medição padrão de uma variante
python3 ../medir.py -n 1e6,1e7 -t 1,2,4,8,16 -r 7 --cflags=-O3 --par variantes/blocos.c --saida variantes/B_O3/blocos
```

Saídas brutas: `variantes/intercalado_*.txt`, `variantes/A_O2/*/medidas.csv` e `variantes/B_O3/*/medidas.csv` (as rodadas A e B não são intercaladas e são mais ruidosas).
