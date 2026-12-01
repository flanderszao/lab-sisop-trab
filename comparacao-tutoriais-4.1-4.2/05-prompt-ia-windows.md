# 5. Prompt para executar a coleta Windows com uma IA local

## Antes de colar o prompt

1. Abra uma janela do VS Code **localmente no Windows** ou Windows Terminal. Na janela Codespaces, o terminal é remoto e executa Linux.
2. Confirme no PowerShell que `Get-Location` aponta para `C:\...` e que `[Environment]::OSVersion.Version` reporta Windows. Não use WSL para a coleta Windows.
3. Use a pasta temporária indicada abaixo. Não dê à IA autorização para alterar configurações do SO, instalar programas ou executar como administrador.
4. Se a IA não puder rodar comandos, peça apenas o código e execute-o você no PowerShell; depois envie as saídas para análise.

## Prompt pronto para copiar

```text
Estou coletando dados para um trabalho de Sistemas Operacionais que compara os Tutoriais 4.1 e 4.2 (Linux versus Windows). Execute somente medições não destrutivas no Windows nativo.

AMBIENTE E LIMITES
- Primeiro verifique e mostre `Get-Location`, `[Environment]::OSVersion.Version` e `$env:PROCESSOR_ARCHITECTURE`. Se estiver em WSL, SSH, Codespaces ou Linux, pare e avise; não simule Windows.
- Trabalhe somente em `$env:TEMP\sisop-win-comparison`. Não altere o repositório.
- Não use administrador, não instale/baixe ferramentas, não altere pagefile, registro, política de memória, segurança, limites ou configurações globais.
- Não faça teste de OOM/pressão; não faça alocação ilimitada. Use somente o experimento adicional limitado a 16 MiB descrito abaixo.
- Registre comandos, versões, código usado, saída integral e erros. Nunca invente resultados.

ETAPA A — AMBIENTE E TUTORIAL 4.1
1. Registre data/hora, edição/versão/build/arquitetura do Windows, RAM total/disponível e processadores. Use PowerShell/CIM e mostre os comandos.
2. Capture uma amostra de processos com Name, Id, WorkingSet64, PrivateMemorySize64, VirtualMemorySize64 e PagedMemorySize64 via Get-Process. Explique que esses campos não são equivalentes exatos a Linux RSS/VIRT/Swap.
3. Se a interface estiver disponível sem instalar nada, registre no Gerenciador de Tarefas ou Monitor de Desempenho os valores de memória em uso/disponível/confirmada e pagefile. Anote os nomes exatos, unidade e ferramenta; se não localizar um contador, registre como indisponível.
4. Não tente reproduzir buddy/slab ou alterar overcommit: são mecanismos Linux específicos. Explique quais itens do Tutorial 4.1 não têm equivalente direto nesta coleta.

ETAPA B — TUTORIAL 4.2
Crie um programa C nativo Windows na pasta temporária que declare uma global inicializada, uma global sem inicialização explícita, uma função e uma variável local. Imprima PID e os endereços dessas quatro amostras. Para cada endereço chame VirtualQuery e imprima BaseAddress, RegionSize, State, Protect e Type, traduzindo os valores conhecidos. Se uma consulta falhar, reporte o erro. Não use driver; não tente acessar estruturas internas do kernel.

Compile com MSVC já instalado, se disponível, ou MinGW já instalado. Não baixe ferramentas. Use otimização desabilitada, registre compilador, versão, arquitetura e comando exato. Não assuma que flags de GCC funcionem no MSVC.

ETAPA C — INVESTIGAÇÃO EXTRA LIMITADA
Implemente ou descreva um teste finito com duas fases: (1) região anônima de 16 MiB tocando uma posição por página; (2) arquivo temporário de 16 MiB mapeado e tocado da mesma maneira. Registre a linha de base, cada fase e a coleta após liberar memória/arquivo. Mantenha o processo identificável enquanto as métricas são coletadas. Remova apenas o arquivo temporário criado pelo teste. Se o compilador/código adequado não estiver disponível, não improvise uma medição: entregue o motivo e pare nessa etapa.

RELATÓRIO
- Para o Windows, mostre valores e unidades observados, PID do processo, regiões VirtualQuery e saída integral.
- Compare somente categorias e tendências com os dados Linux fornecidos; não compare endereços absolutos.
- Contexto Linux medido: Buildroot/QEMU, Linux 4.13.9 i686, QEMU 6.2.0, 512 MiB, sem swap. Tutorial 4.1 em repouso reportou MemTotal 511376 kB, MemAvailable 496684 kB, SwapTotal 0 kB, overcommit_memory=0, overcommit_ratio=50, CommitLimit=255688 kB e Committed_AS=2004 kB. Tutorial 4.2 usou executável Linux ET_EXEC sem PIE e reportou DATA 0x804c008, BSS 0x804c034, CODE 0x80491ac, STACK local 0xbf9c71fc; `/proc/97/maps` e módulo de teste concordaram nas 19 VMAs. Isso é uma execução específica, não valores esperados no Windows.
- Explique limitações: o Linux já medido é VM i686 de 512 MiB e o Windows poderá ser host x64 com outros recursos; Windows WorkingSet/PrivateMemory e Linux RSS/VIRT/Committed_AS não são definições idênticas.
- Marque claramente cada item como executado, não disponível ou não executado. Não afirme que Windows possui `/proc`, buddy/slab ou OOM killer Linux.
```

## Depois da coleta

Guarde a saída integral, incluindo erros e comandos. Transcreva os dados no [modelo de coleta](06-modelo-de-coleta.md). Compartilhe a saída com quem for redigir a análise; não use somente um resumo gerado pela IA. Se uma etapa não foi executada, mantenha-a marcada como pendente.
