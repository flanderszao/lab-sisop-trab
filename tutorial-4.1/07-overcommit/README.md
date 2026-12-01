# Atividade 7 — política de overcommit

## Objetivo

Observar a política de contabilização de compromissos de memória e como ela afeta a resposta a novas reservas.

## Leitura inicial

Na VM descartável, consulte:

```sh
cat /proc/sys/vm/overcommit_memory
cat /proc/sys/vm/overcommit_ratio
grep -E '^(CommitLimit|Committed_AS|MemAvailable|SwapTotal|SwapFree):' /proc/meminfo
```

Os valores e a disponibilidade das interfaces dependem do kernel/configuração. Consulte a documentação da versão em execução antes de interpretar os resultados.

## Mudança experimental

O tutorial demonstra valores `0`, `1` e `2`, e altera a razão de overcommit. Mudanças em `/proc/sys/vm/*` são globais à VM e requerem privilégios; não as aplique no host nem numa VM compartilhada/importante.

Se a comparação for aprovada pelo responsável pelo ambiente, faça-a somente numa VM descartável:

1. Registre os valores originais de `vm.overcommit_memory` e `vm.overcommit_ratio`.
2. Altere um parâmetro por vez, usando `sysctl -w vm.overcommit_memory=<valor>` ou `sysctl -w vm.overcommit_ratio=<valor>`.
3. Registre novamente `CommitLimit`, `Committed_AS`, `MemAvailable` e swap; rode apenas o experimento limitado do [guia de OOM](../06-oom-experiments/README.md).
4. Restaure explicitamente os valores originais antes de encerrar a VM e confirme a leitura.

Não use os exemplos numéricos de alocações do tutorial como previsão: o limite estrito depende dos recursos e das regras de contabilização do kernel. A política 1 permite sobrecompromisso mais permissivo, não RAM física adicional; a política 2 aplica contabilização mais estrita conforme as regras documentadas para aquela versão.

## Evidência

| Ensaio | `overcommit_memory` | `overcommit_ratio` | `CommitLimit` | `Committed_AS` | Evento observado |
|---|---:|---:|---:|---:|---|
| Original | a coletar | a coletar | a coletar | a coletar | |
| Política A | a coletar | a coletar | a coletar | a coletar | |
| Política B | a coletar | a coletar | a coletar | a coletar | |

Guarde o valor anterior e o valor restaurado. Uma tabela sem medições reais deve permanecer marcada “a coletar”.
