# Tutorial 4.1 — resultados e análise orientada por T4

## Escopo e relação com o enunciado

O enunciado em `T4.txt` pede uma investigação dos mecanismos de gerência de memória do Linux e de pelo menos outro sistema operacional, apoiada por conceitos da disciplina, pesquisa complementar e evidência prática que extrapole os tutoriais. Ele também exige análise crítica das decisões de projeto — não apenas uma lista de características.

Este relatório organiza a investigação do Tutorial 4.1. Foi realizado um boot do Buildroot/QEMU com consultas não destrutivas; os dados dessa execução estão separados abaixo. Os exemplos do tutorial original não são apresentados como medições. As demais linhas “a coletar” continuam pendentes de ensaios próprios no Buildroot/QEMU e no sistema operacional escolhido.

Os passos do Tutorial 4.1 foram separados em [READMEs por atividade](tutorial-4.1/README.md), incluindo alertas para os ensaios que podem causar OOM ou alterar parâmetros globais.

## Análise do tutorial

O tutorial apresenta uma sequência de ferramentas em camadas:

1. `free` resume RAM e swap, enquanto `/proc/meminfo` expõe contadores do kernel com mais detalhe.
2. `vmstat` ajuda a observar estatísticas ao longo do tempo, e `top`/`htop` mostra métricas associadas a processos.
3. `/proc/buddyinfo` e `/proc/slabinfo` aproximam a observação de alocadores internos do kernel: disponibilidade de blocos de páginas e caches de objetos.
4. Os ensaios de `malloc` com páginas não tocadas e tocadas distinguem reserva de espaço virtual da materialização de páginas. Overcommit permite que a aceitação de reservas não corresponda imediatamente a RAM disponível; sob pressão, o resultado depende de política, swap, cgroups, kernel e carga concorrente.
5. `ulimit`/`RLIMIT_STACK` mostra uma restrição por processo diferente da pressão global tratada pelo OOM killer.

Uma leitura crítica deve evitar inferências simplistas. “RAM livre” não é sinônimo de memória utilizável, RSS pode contar páginas compartilhadas mais de uma vez, e estatísticas de kernel não revelam sozinhas a causa de uma mudança. Os campos, unidades e ferramentas mudam com versão, arquitetura e distribuição. A comparação deve explicar essas limitações e documentar a configuração do ensaio.

## Resultados a coletar

| Atividade | Evidência | Resultado |
|---|---|---|
| `free` e `/proc/meminfo` em repouso | saída bruta, kernel, RAM e swap | coletado no [teste QEMU](tutorial-4.1/10-teste-qemu/README.md) |
| `vmstat` em repouso e sob carga controlada | série temporal e duração | `vmstat -s` coletado após instalar procps-ng; série sob carga a coletar |
| `top`/`htop` para processo escolhido | VIRT, RES, SHR e estado do processo | `top` e `htop --version` coletados; teste sob carga a coletar |
| buddy/slab | `/proc/buddyinfo`, `/proc/slabinfo`, ferramenta disponível | `/proc` coletado; `slabtop -o` coletado após instalar procps-ng |
| alocação sem tocar vs. tocar páginas | memória antes/durante/depois, política e evento final | a coletar em VM isolada |
| overcommit | valores originais e testados, CommitLimit, Committed_AS e restauração | parâmetros lidos; ensaios de mudança a coletar em VM isolada |
| limite de pilha | limites soft/hard e comportamento do processo controlado | limite soft lido; teste de comportamento a coletar |

Não preencha valores a partir das saídas ilustrativas incluídas no HTML: elas pertencem ao ambiente e à versão descritos pelo material da disciplina.

## Execução realizada no Buildroot/QEMU

Foi feita uma inicialização sem rede, com 512 MiB de RAM virtual e somente consultas de leitura. O convidado chegou ao shell de root. Depois da coleta, uma inicialização final foi encerrada com `sync; poweroff` (QEMU exit 0). O rootfs foi verificado offline com `e2fsck`; o estado final ficou `clean` e uma verificação somente leitura terminou sem erros.

- QEMU: 6.2.0 (`buildroot/output/host/bin/qemu-system-i386`).
- Kernel/arquitetura reportados pelo convidado: `Linux buildroot 4.13.9 #1 SMP Tue Dec 1 06:28:20 UTC 2026 i686 GNU/Linux`.
- RAM configurada: 512 MiB; na coleta inicial o convidado reportou `MemTotal: 511376 kB`.
- Swap: não configurada (`SwapTotal: 0 kB`).
- Na coleta inicial: `MemFree: 502004 kB`, `MemAvailable: 496684 kB`, `SwapFree: 0 kB`; `free -m` reportou total 499 MiB, usada 7 MiB, livre 490 MiB, buff/cache 2 MiB e disponível 485 MiB.
- `top` (coleta inicial com BusyBox): 9396K usada e 501980K livre; CPU indicou 91% idle na amostra.
- `/proc/vmstat`, `/proc/buddyinfo` e `/proc/slabinfo` estavam acessíveis. Na coleta inicial, `vmstat` não estava instalado; após habilitar procps-ng, `vmstat -s` reportou 511408 K de memória total. `slabtop -o` e `htop --version` também funcionaram (`htop 3.1.2`).
- Parâmetros somente leitura: `overcommit_memory=0`, `overcommit_ratio=50`, `CommitLimit=255688 kB`, `Committed_AS=2004 kB` e limite soft de pilha de 8192 KiB.

O kernel reportou `nr_free_pages 125501` em `/proc/vmstat`. `/proc/buddyinfo` mostrou zonas DMA e Normal; `/proc/slabinfo` apresentou caches, por exemplo `RAWv6` e `UDPv6`. A saída completa está no [teste QEMU](tutorial-4.1/10-teste-qemu/README.md). Esses dados são uma fotografia de uma VM recém-iniciada, não uma medição sob carga nem uma comparação entre sistemas.

### Como a imagem foi construída

A compilação inicialmente falhou porque o `.config` solicitava `qemu_x86_custom_defconfig`, inexistente em `output/build/linux-custom/arch/x86/configs/`. A configuração persistente foi corrigida para selecionar `board/qemu/x86/linux.config` mantendo o kernel 4.13.9, e habilita agora procps-ng e htop. As imagens resultantes foram reconstruídas e verificadas no QEMU.

### Limites desta execução

Não foram executados os programas de pressão de memória, mudanças de overcommit, teste de estouro de pilha nem workload comparativo. O convidado não tinha swap e estava praticamente ocioso; portanto, esta coleta confirma apenas boot e disponibilidade das interfaces no ambiente observado. Os ensaios sob carga e a comparação entre sistemas continuam pendentes.

## Investigação comparativa que extrapola o tutorial

### Pergunta proposta

Como o Linux e o FreeBSD diferem na observabilidade e na resposta à pressão de memória quando um processo reserva e toca regiões anônimas, comparado a um caso de mapeamento apoiado por arquivo?

O FreeBSD é uma opção de comparação, não uma exigência; escolha e registre o sistema alternativo antes dos ensaios. Caso seja usado Windows ou outro sistema, reformule as métricas usando sua documentação oficial e evite tratar métricas homônimas como equivalentes sem verificar a definição.

### Metodologia

1. Use VMs descartáveis e a mesma quantidade de RAM e swap (ou documente a impossibilidade de equipará-las) nos dois sistemas. Registre versões, arquitetura, hypervisor e limites de recursos.
2. Use um workload finito e reproduzível, com tamanho máximo explícito, que aloque blocos pequenos em incrementos, toque uma página por bloco e libere as alocações. Para o caso adicional, compare mapeamento anônimo com arquivo temporário de tamanho controlado; documente escrita/leitura, cache e limpeza. Não use alocação infinita.
3. Faça pelo menos três execuções por caso após reiniciar a VM; mantenha constantes o tamanho do workload, a carga inicial e o intervalo de amostragem.
4. Colete antes, durante e após cada execução: memória disponível/residente por processo, paginação/swap, falhas de página se disponíveis, resultado da alocação, latência/duração e mensagens de pressão/OOM. Identifique exatamente a ferramenta e a definição de cada contador em cada sistema.
5. Varie uma dimensão por vez (por exemplo, anônimo versus arquivo; depois política/limite), documente os resultados discrepantes e restaure configurações.

Essa extensão relaciona alocação virtual a page cache e paginação, conceitos ausentes ou pouco explorados no exercício básico. A comparação só é válida se as diferenças de métrica, implementação, versão e limites forem explicitadas. Uma tabela final deve separar observação direta, interpretação e explicação baseada em fonte.

### Quadro para comparação

| Aspecto | Linux | Sistema alternativo | Evidência/fonte |
|---|---|---|---|
| Reserva e compromisso de memória | a coletar/documentar | a coletar/documentar | |
| Memória residente e compartilhada | a coletar/documentar | a coletar/documentar | |
| Paginação, swap e page cache | a coletar/documentar | a coletar/documentar | |
| Pressão e encerramento de processos | a coletar/documentar | a coletar/documentar | |
| Alocadores de páginas/objetos | a coletar/documentar | a coletar/documentar | |
| Limites por processo/contêiner | a coletar/documentar | a coletar/documentar | |

## Documentação a consultar para a comparação

Priorize fontes primárias, específicas da versão observada e com semântica das métricas:

- **Linux:** documentação oficial do kernel sobre [overcommit accounting](https://docs.kernel.org/admin-guide/mm/overcommit-accounting.html) e [interfaces de `/proc`](https://docs.kernel.org/filesystems/proc.html); código-fonte correspondente à versão testada (por exemplo, `mm/page_alloc.c` e `mm/oom_kill.c`); man-pages de ferramentas e interfaces (`free(1)`, `vmstat(8)`, `getrlimit(2)`, `proc(5)`), além da documentação do procps-ng ou BusyBox conforme a implementação instalada.
- **FreeBSD, se escolhido:** FreeBSD Handbook e Architecture Handbook, documentação oficial de sysctl e páginas de manual (`vmstat(8)`, `sysctl(8)`, `getrlimit(2)`), além do código-fonte da mesma release. Para outra escolha, use o manual técnico e as APIs oficiais do fornecedor/projeto.
- **Buildroot/QEMU:** documentação da versão usada e a configuração efetiva da imagem; consulte também `buildroot/board/qemu/x86/readme.txt` deste checkout para o comando de referência local.
- **Comparação acadêmica:** livros/artigos de sistemas operacionais revisados por pares sobre memória virtual, políticas de substituição, alocadores e pressão de memória. Use-os para explicar mecanismos, não como substitutos dos dados experimentais.

Registre título, entidade autora, versão/data, URL, data de acesso e a afirmação que cada fonte sustenta. Prefira documentação oficial atual e código da versão testada; blogs, respostas de fóruns e material sem versão servem no máximo como pistas secundárias.

## Conclusão provisória

Com as informações fornecidas até agora, é possível analisar a metodologia e apontar o que medir, mas não afirmar qual sistema teve melhor desempenho nem reportar resultados empíricos. A conclusão do trabalho deve ser escrita após preencher as tabelas com dados próprios, discutir limites experimentais e confrontar as observações com documentação técnica dos dois sistemas.
