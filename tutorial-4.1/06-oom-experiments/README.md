# Atividade 6 — alocação, overcommit e OOM

## Objetivo

Investigar como reservar memória virtual difere de tocar as páginas e como a política do kernel responde à pressão de memória.

## Os três cenários do tutorial

O tutorial propõe três padrões: alocar blocos de 1 MiB sem guardar/tocar a região; alocar e preencher cada bloco; e reservar várias regiões para depois percorrê-las e preenchê-las. Eles exercitam comportamentos diferentes:

1. Reservas ainda não tocadas podem aumentar o espaço virtual sem consumir imediatamente a mesma quantidade de RAM.
2. Escrever em cada bloco faz as páginas tornarem-se residentes; a pressão física pode crescer muito mais depressa.
3. Reservar primeiro e tocar depois separa a aceitação da reserva do custo de materializar as páginas.

No primeiro padrão, perder o ponteiro não libera a alocação: o processo mantém a memória até terminar. Os resultados variam conforme kernel, arquitetura, RAM, swap, overcommit, limites de cgroup e concorrência.

## Procedimento seguro

**Não execute os programas ilimitados do tutorial no host.** Eles podem consumir recursos, acionar o OOM killer, encerrar processos alheios ou travar a VM.

1. Use uma VM descartável, com snapshot, sem dados importantes e sem serviços de produção.
2. Limite a memória da VM e documente RAM e swap. O repositório inclui uma configuração QEMU x86; veja o guia [Buildroot/QEMU](../09-buildroot-qemu/README.md).
3. Antes do ensaio, recolha `free`, `/proc/meminfo`, `vmstat` e a configuração de overcommit. Anote qualquer limite de memória de cgroup.
4. Modifique o exemplo para ter um limite explícito e baixo de iterações, guarde todos os ponteiros e libere as regiões no encerramento normal. Use passos pequenos, monitore o console e interrompa ao primeiro sinal de pressão anormal.
5. Compare um ensaio sem tocar páginas com outro que toque as páginas reservadas. Faça uma variável por vez, reinicie a VM entre políticas diferentes e guarde as saídas/logs.
6. Observe se ocorreu falha de alocação, sinal de término ou mensagem do OOM killer. Não considere “o processo foi morto” evidência suficiente sem consultar o log e a pressão observada.

`timeout` limita duração, mas não limita memória; não é contenção suficiente. Uma VM também não isola todos os riscos se o hypervisor ou o host estiverem sem recursos. Se não for possível impor limites e recuperar o ambiente, não realize o teste de pressão.

## Resultado e análise

Não há valores de execução registrados neste README. Registre os números observados, política, configuração e evento final, e compare apenas ensaios equivalentes. As saídas ilustrativas de 176956 MiB e 1029 MiB no tutorial pertencem ao ambiente descrito no próprio tutorial e não são metas nem resultados esperados para este trabalho.
