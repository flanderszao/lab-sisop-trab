# Atividade 4 — `top` e `htop`

## Objetivo

Inspecionar a memória contabilizada por processo e entender por que memória virtual, residente e compartilhada são métricas diferentes.

## Procedimento

```sh
top
```

Se `htop` estiver instalado, execute-o também. Caso contrário, registre que ele não faz parte da imagem; não o instale na VM de referência sem anotar a alteração. Em `top`, procure `VIRT`, `RES`, `SHR` e `%MEM`. Os atalhos para ordenar e atualizar variam entre versões.

Para observar um processo específico, registre o PID e, se presente:

```sh
grep -E '^(VmSize|VmRSS|RssAnon|RssFile|RssShmem|VmSwap)' /proc/<PID>/status
```

Substitua `<PID>` pelo número real do processo. O processo pode terminar entre as coletas.

## Como interpretar

- `VIRT`/`VmSize` cobre mapeamentos virtuais; inclui regiões que podem não estar residentes.
- `RES`/`VmRSS` estima páginas residentes associadas ao processo. RSS pode contar páginas compartilhadas em mais de um processo.
- `SHR` é uma aproximação de regiões compartilhadas; não deve ser subtraída mecanicamente de RSS para obter “RAM exclusiva”.
- `%MEM` depende do denominador reportado pela ferramenta e do ambiente; compare com cautela em contêineres e VMs.
- Bibliotecas, arquivos mapeados, páginas ainda não tocadas e memória compartilhada explicam diferenças entre VIRT e RES.

Para investigação mais detalhada, consulte `/proc/<PID>/smaps_rollup` quando o kernel oferecer esse arquivo. Não some métricas de interfaces diferentes sem verificar suas definições.

## Evidência a registrar

Escolha um processo estável, guarde seu comando/PID e registre VIRT, RES, SHR e os campos de `status`. Repita durante carga conhecida e após encerrá-la, sem usar o exemplo como medição da sua VM.
