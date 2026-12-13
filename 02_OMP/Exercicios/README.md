# Exercícios OpenMP — SSC0903

Enunciados para recriar os códigos das aulas sem consultar a implementação. Cada arquivo diz o que o programa deve fazer, entrada, saída e como validar. Resolva e só depois compare com a pasta original.

| Pasta | Origem | Tema |
|-------|--------|------|
| [01-introducao](01-introducao/) | `05-01-SSC0903-OMP-Introd-Progs-CodigosUSadosEmSala` | região paralela, `for`, `critical`, `reduction`, `schedule`, `collapse`, aninhamento, `sections` |
| [02-tasks](02-tasks/) | `05-03-SSC0903-OMP-Tasks-CodigosUsadosEmAula` | `single`, `task`, `taskwait`, `depend`, ambiente de dados de tasks |
| [03-sincronizacao-desempenho](03-sincronizacao-desempenho/) | `07-encontra_max_vet_aula_sync_e_desemp` | locks, lock aninhável, estratégias de redução do maior elemento |
| [04-vetorizacao](04-vetorizacao/) | `09-vetorizacao-codigos` | autovetorização, `simd`, `parallel for simd`, `declare simd` |

## Ordem sugerida

1. `01-introducao`: 01 → 02-01a → 02-02 → 02-03a → 03-01 → 03-02 → 04 → 05-01 → 05-02
2. `03-sincronizacao-desempenho`: 07-00a → 07-00b → 07-01 → 07-02a → 07-02b → 07-03 → 07-04
3. `02-tasks`: 08-01 → … → 08-07
4. `04-vetorizacao`: 01a → 01b → 03

Nas séries sequencial × paralelo, sempre registre tempos numa tabela e calcule speedup.
