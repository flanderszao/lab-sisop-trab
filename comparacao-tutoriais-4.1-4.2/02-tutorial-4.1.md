# 2. Tutorial 4.1 — ferramentas e métricas

O Tutorial 4.1 percorre estado geral da memória, atividade do sistema, memória por processo, alocadores do kernel, alocação/overcommit/OOM e limite de pilha. Este guia indica quais evidências recolher e como relacioná-las ao Windows sem declarar equivalência indevida.

## Coleta base — sem carga artificial

### Linux

No Buildroot/QEMU, usar os comandos disponíveis:

```sh
uname -a
free -h
cat /proc/meminfo
vmstat -s
vmstat 1 5
top -b -n 1
cat /proc/buddyinfo
cat /proc/slabinfo
cat /proc/sys/vm/overcommit_memory
cat /proc/sys/vm/overcommit_ratio
ulimit -Ss
ulimit -Hs
```

`vmstat` e `slabtop` podem depender de procps-ng; `htop` pode não estar instalado. Anote a ferramenta/versão e não instale ou altere o sistema durante uma rodada sem registrar a mudança. Para um processo específico, use também `grep` nos campos `VmSize`, `VmRSS`, `RssAnon`, `RssFile`, `RssShmem` e `VmSwap` de `/proc/<PID>/status`.

### Windows PowerShell

Abra PowerShell **local** no Windows, não uma sessão WSL ou terminal remoto do Codespace. Capture informação geral:

```powershell
Get-Date -Format o
[Environment]::OSVersion.Version
$env:PROCESSOR_ARCHITECTURE
Get-CimInstance Win32_OperatingSystem |
  Select-Object Caption, Version, BuildNumber, OSArchitecture,
    TotalVisibleMemorySize, FreePhysicalMemory,
    TotalVirtualMemorySize, FreeVirtualMemory
```

Capture uma amostra dos processos e destaque o processo de teste quando existir:

```powershell
Get-Process |
  Sort-Object WorkingSet64 -Descending |
  Select-Object -First 10 Name, Id, WorkingSet64,
    PrivateMemorySize64, VirtualMemorySize64, PagedMemorySize64
```

Registre ainda, pela interface nativa do Windows, a memória **Em uso**, **Disponível**, **Confirmada/Committed** e o tamanho do arquivo de paginação se esses dados estiverem visíveis em Gerenciador de Tarefas ou Monitor de Desempenho. A nomenclatura pode variar por idioma e versão. Se usar contadores do Monitor de Desempenho, salve o nome exato e a unidade do contador; não copie nomes localizados de outra instalação.

No Windows, `WorkingSet64` descreve memória residente do processo; `PrivateMemorySize64` descreve memória privada comprometida e `VirtualMemorySize64` o espaço virtual reportado pela API. `PagedMemorySize64` não deve ser interpretado automaticamente como bytes atualmente gravados no pagefile. Valide as definições na documentação da versão .NET/Windows usada.

## Matriz de relação entre ferramentas

| Conceito do Tutorial 4.1 | Linux observado | Observação Windows possível | Limite da comparação |
|---|---|---|---|
| RAM total/disponível | `free`, `/proc/meminfo` | `Win32_OperatingSystem`, Gerenciador de Tarefas | definições de “disponível” diferem; registrar unidade e definição |
| Paginação/swap | `vmstat`, `/proc/vmstat`, swap em `meminfo` | Monitor de Desempenho, atividade de paginação e pagefile | paginação de arquivos e pagefile não é o mesmo contador |
| Memória de processo | `top`, `VmSize`, `VmRSS`, `VmSwap` | `Get-Process`, Gerenciador de Tarefas, VMMap se já instalado | VIRT/RSS não correspondem exatamente a virtual/working set |
| Buddy/slab | `/proc/buddyinfo`, `/proc/slabinfo`, `slabtop` | sem visualização direta equivalente no espaço de usuário comum | estruturas internas Linux não devem ser “comparadas” com um contador superficial do Windows |
| Overcommit/commit | `overcommit_memory`, `CommitLimit`, `Committed_AS` | memória comprometida e limite de commit/pagefile | políticas e contabilização são diferentes; não alterar parâmetros para igualar |
| Limite de pilha | `ulimit`, `getrlimit(RLIMIT_STACK)` | limites de stack do executável/thread e APIs Windows | comportamento e configuração são específicos da plataforma |

O Windows não oferece `/proc` nem as estruturas internas Linux `buddy`/`slab`. Compare a finalidade e o nível de observação, deixando claro quando não há equivalente direto.

## Experimento do tutorial: alocar sem pressão perigosa

Os casos originais de alocar quantidades crescentes até OOM não são um requisito para comparar no computador pessoal. Não execute os exemplos ilimitados. Para este trabalho:

- classifique os resultados do tutorial sobre OOM/overcommit como **conceitos específicos do Linux**;
- registre somente os valores atuais de overcommit no Linux, sem alterá-los;
- para comparação prática entre OSes, use o workload limitado da [investigação adicional](04-investigacao-extra.md);
- não tente reproduzir OOM no Windows nem mude pagefile ou limites globais;
- quando discutir OOM/commit do Windows, use documentação oficial, sem afirmar que os eventos são equivalentes ao OOM killer Linux.

## Resultado Linux já disponível

A coleta em repouso do QEMU reportou 512 MiB configurados, `MemTotal: 511376 kB`, `MemAvailable: 496684 kB`, `SwapTotal: 0 kB`; `overcommit_memory=0`, `overcommit_ratio=50`, `CommitLimit=255688 kB` e `Committed_AS=2004 kB`. `vmstat -s`, `slabtop -o` e `htop --version` foram verificados após habilitar pacotes no Buildroot. Use o relatório [Tutorial 4.1 — resultados](../tutorial%204.1%20resultados.md) e o guia [teste QEMU](../tutorial-4.1/10-teste-qemu/README.md) para os dados completos.

Isso é uma linha de base em repouso, não uma execução de pressão. Preencha a coleta Windows com dados próprios; não estime valores para completar a tabela.
