# Atividade 2 — `/proc/meminfo`

## Objetivo

Examinar os contadores de memória expostos pelo kernel e relacioná-los com o resumo do comando `free`.

## Procedimento

```sh
cat /proc/meminfo
grep -E '^(Mem|Swap|Buffers|Cached|Active|Inactive|Dirty|Writeback|AnonPages|Mapped|Shmem|Slab|SReclaimable|SUnreclaim|PageTables|CommitLimit|Committed_AS|HugePages|Hugepagesize)' /proc/meminfo
```

Se disponível, compare os campos `MemTotal`, `MemFree`, `MemAvailable`, `Buffers`, `Cached`, `SwapTotal` e `SwapFree` com `free -k`. Registre a distribuição e a versão do kernel: os campos e sua semântica podem evoluir.

## Como interpretar

- A maioria das quantidades é apresentada em kB (KiB na prática); campos como `HugePages_Total` são contagens.
- `MemFree` conta páginas livres agora; `MemAvailable` é uma estimativa do kernel que considera memória recuperável.
- `Active`/`Inactive` e suas categorias ajudam a entender páginas anônimas e apoiadas por arquivo; não equivalem simplesmente a “em uso” e “livre”.
- `Dirty` são páginas modificadas que aguardam gravação; `Writeback` são páginas em processo de gravação.
- `AnonPages`, `Mapped`, `Shmem`, `Slab`, `SReclaimable`, `SUnreclaim` e `PageTables` descrevem categorias diferentes e não devem ser somadas sem considerar sobreposições e as definições daquela versão.
- `CommitLimit` e `Committed_AS` são relevantes para a política de overcommit; `Committed_AS` representa compromisso contabilizado, não necessariamente RAM residente.
- Campos de huge pages descrevem páginas grandes configuradas/contabilizadas, que não são intercambiáveis com todas as páginas comuns.

O arquivo é uma interface de observabilidade, não uma especificação imutável: use documentação do kernel da mesma versão da VM.

## Evidência a registrar

Guarde a saída bruta e anote kernel, arquitetura, RAM, swap, política de overcommit e atividade concorrente. Repita a coleta em repouso e durante um experimento controlado; não compare valores de máquinas com configurações diferentes sem explicitar as diferenças.
