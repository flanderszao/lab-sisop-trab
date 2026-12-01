# 3. Tutorial 4.2 — regiões do processo

## Objetivo

Correlacionar amostras de endereço de código, dados inicializados, BSS e pilha com as regiões e permissões reportadas por cada sistema.

## Execução Linux

O programa [seg.c](../tutorial-4.2/02-programa-c/seg.c) e o módulo [mem_exp.c](../tutorial-4.2/03-modulo-kernel/mem_exp.c) já foram executados no Buildroot/QEMU. O programa ficou ativo durante a leitura de `/proc/<PID>/maps`; o módulo foi compilado para Linux 4.13.9, carregado somente no QEMU descartável com o PID do processo de teste, e removido ao final.

Dados de uma execução QEMU: DATA `0x804c008`, BSS `0x804c034`, CODE `0x80491ac`, STACK local `0xbf9c71fc`; o endereço de código caiu numa região `r-xp`, dados/BSS numa região `rw-p` do executável e a variável local na região `[stack]`. O módulo e `/proc/97/maps` concordaram nas 19 VMAs. Consulte o [relatório de resultados do Tutorial 4.2](../tutorial%204.2%20resultados.md) para endereços e saídas completos.

## Execução Windows

O processo Windows deve ser um programa C nativo e consultar `VirtualQuery` para os endereços amostrados. Para cada região, registre:

- `BaseAddress` e `RegionSize`;
- `State` (`MEM_COMMIT`, `MEM_RESERVE`, `MEM_FREE`);
- `Protect` (por exemplo, leitura, escrita e execução);
- `Type` (`MEM_IMAGE`, `MEM_PRIVATE`, `MEM_MAPPED`);
- arquitetura, PID, compilador e flags de compilação.

Use uma variável global inicializada, uma global sem inicialização explícita, endereço de função e variável local como amostras didáticas. Faça a consulta a partir do próprio processo. Mantenha-o vivo com uma espera por Enter apenas se também for útil verificar os dados externamente; `VirtualQuery` já fornece a região no próprio programa. Não instale ferramentas de terceiros; VMMap só pode ser usado se já estiver disponível e deve ser identificado como ferramenta opcional.

O roteiro executável para uma IA local no Windows está em [prompt-ia-windows.md](05-prompt-ia-windows.md).

## Como correlacionar sem forçar equivalências

| Amostra | Linux | Windows | Interpretação comparável |
|---|---|---|---|
| Código | endereço da função em `maps`, normalmente página executável do ELF | endereço da função e região consultada por `VirtualQuery` | região que contém instruções; comparar proteção e tipo, não base numérica |
| Dados inicializados | variável global em região gravável do executável | variável global na região retornada para o endereço | armazenamento global inicializado; seção e agrupamento dependem do loader |
| BSS | global não inicializada, frequentemente na mesma VMA gravável que dados | global sem inicialização; pode compartilhar região com outros dados | BSS é conceito de imagem/loader, não necessariamente uma região virtual isolada |
| Pilha | variável local dentro de `[stack]` | variável local dentro da região de stack do thread | pilha do thread; não confundir endereço local com limite/campo de stack |
| Outras regiões | heap, bibliotecas, `[vdso]`, arquivos e anônimas | heaps, DLLs (`MEM_IMAGE`), mapeamentos e áreas privadas | inventário de espaço virtual, com semânticas específicas por OS |

Linux `mm_struct` e VMAs são detalhes internos; o módulo usado é específico ao kernel 4.13.9 e não deve ser compilado/carregado no Windows. `/proc/<pid>/maps` é interface Linux. No Windows, `VirtualQuery` é a API de inspeção; os nomes de seção do ELF não são idênticos às seções PE/COFF.

## ASLR, PIE e arquitetura

Registre se o executável é PIE/ASLR e as flags de compilação. O teste Linux gravado usou `ET_EXEC` sem PIE no convidado i686; o Windows pode executar x64 com ASLR. Não compare endereço absoluto ou estabilidade entre essas configurações. A conclusão válida deve tratar intervalo, tipo e proteção. Se estudar aleatorização, repita cada sistema várias vezes e registre deslocamentos sem desativar proteções.
