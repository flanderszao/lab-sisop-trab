# Etapa 1 — conceitos de segmentos

## Objetivo

Relacionar as regiões tradicionais de um processo às regiões virtuais que o kernel mapeia.

## Segmentos observados

- **Código/texto:** instruções executáveis do programa, tipicamente mapeadas como leitura e execução.
- **Dados inicializados:** variáveis globais/estáticas com valor inicial explícito.
- **BSS:** variáveis globais/estáticas sem inicialização explícita (inicializadas com zero pelo carregador).
- **Heap:** memória dinâmica do processo; `brk`/`sbrk` pode estender uma região, e `malloc` também pode usar mapeamentos anônimos.
- **Pilha:** chamadas de função e variáveis automáticas; a pilha principal pode crescer sob demanda.

“Segmentos” aqui descreve partes do espaço de endereçamento do processo; não significa necessariamente a técnica de segmentação de hardware. Em Linux moderno, código, dados, BSS, heap e stack podem corresponder a uma ou mais VMAs. Bibliotecas compartilhadas, `mmap`, `vdso` e outras regiões também aparecem no mapa.

## User mode e kernel mode

O programa executa normalmente em user mode. Uma chamada de sistema transfere temporariamente o controle ao kernel, mas não transforma o endereço do processo em memória do kernel. `mm_struct` descreve o espaço virtual do processo; cada VMA descreve um intervalo e suas permissões.

## Análise

O tutorial simplifica a divisão para facilitar a visualização. Em particular, BSS não é sinônimo de heap: BSS é a área de variáveis estáticas sem inicializador no ELF; heap é a área de alocação dinâmica. A disposição também depende de PIE, ASLR, arquitetura, ABI, linker, bibliotecas e decisões do kernel.
