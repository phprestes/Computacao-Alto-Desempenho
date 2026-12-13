# Exercício 05-02 — `sections` com paralelismo aninhado

**Arquivo a criar:** `05-02-nested-section.c`
**Conceitos:** `sections`/`section`, paralelismo aninhado habilitado, região paralela dentro de função, `for` dentro de região aninhada.

## Problema

Uma equipe de threads executa 4 seções independentes. Cada seção chama uma função que, por sua vez, abre **outra** região paralela e divide um pequeno laço entre as threads internas.

## Requisitos

1. Constantes: `NT1 = 4` (threads externas), `NT2 = 2` (threads internas e nº de iterações do laço interno).
2. **Habilite** paralelismo aninhado.
3. Função `doTask(int tasknr, int tid01)`:
   - imprime `  doTask:<tasknr>, tid01:<tid01>`;
   - abre região paralela com `NT2` threads (variáveis de consulta privadas);
   - cada thread interna obtém seu id, nº de threads e `omp_in_parallel()`;
   - um `for` compartilhado de `NT2` iterações onde cada iteração imprime:
     ```
     -------- Task<n>, thread 2nd level tid01:<id1>, tid02:<id2>, in_par02:<0/1>, num_threads02:<n>
     ```
4. `main`: região paralela com `NT1` threads; cada thread imprime
   ```
   Thread 1st level==> tid01:<id>, in_par01:<0/1>, num_threads01:<n>
   ```
   e em seguida um bloco `sections` com **4 seções**. A seção `k` imprime
   `---main section k omp_get_thread_num():<id>` e chama `doTask(k, tid01)`.
5. `fflush` após cada `printf`.

## Resultado esperado

- 4 linhas de 1º nível.
- 4 linhas "main section" (uma por seção, cada uma possivelmente em thread diferente).
- Para cada seção, 2 linhas de 2º nível com `num_threads02:2`, `tid02` = 0 e 1.

## Para refletir

- O que muda se o aninhamento for desabilitado?
- `tid01` passado para `doTask` corresponde à thread que executou a seção? Verifique comparando com `omp_get_thread_num()` impresso na seção.

## Compilação

```
gcc 05-02-nested-section.c -o 05-02-nested-section -fopenmp
```
