# Roteiro comparativo — Tutoriais 4.1 e 4.2

Este diretório reúne o roteiro para transformar os exercícios dos Tutoriais 4.1 e 4.2 em uma investigação comparativa do trabalho T4. A comparação escolhida neste roteiro é **Linux versus Windows**, com execução nativa no Windows e referência aos testes Linux já realizados no Buildroot/QEMU.

## O que o trabalho T4 exige

Além de executar os dois tutoriais, T4 pede investigar Linux e pelo menos outro sistema operacional, fazer uma investigação prática que vá além dos passos apresentados e analisar criticamente as diferenças com evidências e fontes técnicas. Uma lista de comandos ou uma descrição dos sistemas não basta.

## Guias

1. [Metodologia e condições de comparação](01-metodologia-e-controles.md) — escolha do comparador, variáveis que devem ser registradas e limitações entre host e VM.
2. [Tutorial 4.1 — ferramentas e métricas](02-tutorial-4.1.md) — o que coletar no Linux e quais observações Windows são comparáveis, sem tratar métricas diferentes como equivalentes.
3. [Tutorial 4.2 — regiões de processo](03-tutorial-4.2.md) — correlacionar código, dados, BSS e pilha usando `/proc/<pid>/maps` no Linux e `VirtualQuery` no Windows.
4. [Investigação prática além dos tutoriais](04-investigacao-extra.md) — experimento limitado de memória anônima versus mapeamento de arquivo.
5. [Prompt para IA no Windows](05-prompt-ia-windows.md) — instruções prontas para executar a coleta em uma sessão local do Windows.
6. [Modelo de coleta e análise](06-modelo-de-coleta.md) — tabelas para registrar ambientes, saídas, fontes, limitações e conclusões.

## O que já foi medido no Linux

Os registros detalhados estão em [resultados do Tutorial 4.1](../tutorial%204.1%20resultados.md) e [resultados do Tutorial 4.2](../tutorial%204.2%20resultados.md). Resumo:

- **Buildroot/QEMU:** Linux 4.13.9 i686, QEMU 6.2.0, 512 MiB de RAM virtual, sem swap. A coleta do Tutorial 4.1 foi de observação em repouso. As ferramentas `free`, `vmstat -s`, `slabtop -o`, `top` e `htop --version` foram verificadas.
- **Linux 4.2 no QEMU:** o programa C sem PIE reportou DATA `0x804c008`, BSS `0x804c034`, CODE `0x80491ac` e STACK `0xbf9c71fc`. `/proc/97/maps` e o módulo de teste enumeraram as mesmas 19 VMAs; o módulo foi removido após o ensaio.
- **Host Linux da coleta anterior:** x86_64, Linux 6.8.0-1070-azure. Não é o Windows e não substitui a comparação de outro sistema operacional.
- **Ainda não coletado:** observações nativas do Windows e o experimento extra controlado. As saídas ilustrativas dos tutoriais não são resultados deste projeto.

## Ordem recomendada

1. Leia a metodologia e registre exatamente onde cada sistema será executado.
2. Faça as coletas não destrutivas do Tutorial 4.1 nos dois ambientes.
3. Faça o teste de regiões do Tutorial 4.2, mantendo o processo vivo apenas durante a captura.
4. Execute o experimento adicional com limites fixos e sem pressão de memória.
5. Preencha o modelo de coleta, associe cada interpretação a uma fonte e escreva a análise crítica.

> **Segurança:** não rode os exemplos ilimitados de OOM, não altere `vm.overcommit_*`, limites de pilha, pagefile ou configurações globais do Windows para esta comparação. O roteiro não exige administrador, driver de kernel, instalação de ferramenta ou teste de estresse.
