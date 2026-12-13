# Exercício 07-00a — Lock simples

**Arquivo a criar:** `07-00a-lock_example.c`
**Conceitos:** `omp_lock_t`, `omp_init_lock`, `omp_set_lock`, `omp_unset_lock`, `omp_destroy_lock`.

## Problema

4 threads repetem 5 vezes um trecho que imprime duas linhas. Garanta, usando um **lock explícito** (não `critical`), que as duas linhas de uma mesma thread saiam sempre **juntas**, sem outra thread intercalando.

## Requisitos

1. Lock global, inicializado antes e destruído depois da região paralela.
2. Região paralela com 4 threads; cada uma, 5 vezes: adquire o lock, imprime
   ```
   Thread <id> - starting locked region
   Thread <id> - ending locked region
   ```
   e libera o lock.

## Resultado esperado

20 pares de linhas; em todo par, `starting` e `ending` são da mesma thread.

## Para refletir

- Remova o lock: as linhas se intercalam?
- Diferença prática entre lock e `critical`.

## Compilação

```
gcc 07-00a-lock_example.c -o 07-00a-lock_example -fopenmp
```
