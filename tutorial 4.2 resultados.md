# Tutorial 4.2 — resultados e análise orientada por T4

## Objetivo e relação com T4

O Tutorial 4.2 investiga como código, dados inicializados, BSS e pilha aparecem no espaço virtual de um processo Linux. Isso atende ao começo do trabalho de T4, mas, sozinho, não é uma comparação entre sistemas nem extrapola suficientemente o tutorial. Para o artigo, os resultados abaixo devem ser complementados por uma execução equivalente em outro sistema operacional e por uma investigação além da simples identificação dos segmentos.

Os passos do tutorial estão divididos em [READMEs por atividade](tutorial-4.2/README.md). Este relatório distingue resultado experimental de hipótese: endereços dependem de compilador, arquitetura, ASLR/PIE, bibliotecas, versão do kernel e ambiente de execução.

## Plano de coleta executado

1. Compilar o [programa C de segmentos](tutorial-4.2/02-programa-c/seg.c) para o host e para i686/uClibc, usando builds sem PIE para facilitar a correlação do executável.
2. Executar cada binário, registrar PID e endereços, e comparar com `/proc/<pid>/maps`.
3. Compilar o [módulo para Linux 4.13.9](tutorial-4.2/03-modulo-kernel/mem_exp.c), carregar somente no QEMU descartável com o PID do processo de teste, e comparar as VMAs e limites de `mm_struct` com `/proc`.
4. Remover o módulo e terminar o processo de teste.

O host e o convidado foram executados; os dados observados estão abaixo. Não se devem generalizar esses endereços para outras execuções ou configurações.

## Análise crítica

- As variáveis globais inicializadas e não inicializadas fornecem endereços de amostra para dados e BSS; uma única VMA gravável pode conter ambas.
- O endereço de uma variável local amostra a pilha, e o endereço da função amostra código. Esses ponteiros não determinam, por si sós, os limites de cada segmento.
- O mapa de memória contém muitas regiões além dos quatro segmentos didáticos: bibliotecas, heap, vDSO, vvar e mapeamentos de arquivos/anônimos.
- BSS não é heap. BSS pertence aos dados estáticos do executável; heap descreve alocação dinâmica, frequentemente associada a `brk` e/ou `mmap`.
- A lista de VMAs e `mm_struct` são detalhes internos que variam entre versões do kernel. O arquivo `/proc/<pid>/maps` é uma interface de observação mais estável, mas sua leitura ainda depende de permissões e contexto do processo.
- A leitura direta por módulo precisa controlar referências e concorrência. O módulo incluído usa referências a task/mm e read-lock da lista de VMAs; ainda assim, é específico ao kernel 4.13.9 e deve ser usado apenas no QEMU de teste.

## Extensão comparativa sugerida

Para extrapolar o exercício, compare um processo PIE e outro não-PIE em Linux e FreeBSD, mantendo arquitetura, compilador e opções equivalentes quando possível. Faça múltiplas execuções após reinicializações e registre o deslocamento das regiões de código/dados/pilha, permissões e nomes das VMAs/mapeamentos. Formule hipóteses sobre ASLR, loader e decisões de layout, e separe diferenças de ABI/arquitetura de diferenças do sistema operacional.

Consulte `proc_pid_maps(5)`, documentação do ELF e do compilador/linker usados, documentação oficial do kernel e código-fonte da versão Linux observada. Para FreeBSD, consulte o manual `procstat(1)`, documentação oficial de processos/memória virtual e fontes da mesma release; valide quais interfaces exibem o mapa equivalente. Use artigos/livros acadêmicos para contextualizar ASLR, ELF e VMAs, não para substituir as medições.

## Resultados observados

| Sistema | Arquitetura/kernel | DATA | BSS | CODE | STACK |
|---|---|---:|---:|---:|---:|
| Host | x86_64, Linux 6.8.0-1070-azure | `0x404030` | `0x404044` | `0x401196` | `0x7ffd3f889a14` |
| Buildroot/QEMU | i686, Linux 4.13.9, 512 MiB | `0x804c008` | `0x804c034` | `0x80491ac` | `0xbf9c71fc` |

O binário de teste foi compilado sem PIE (`ET_EXEC`) nos dois ambientes. O QEMU foi iniciado sem interface de rede. No host, os endereços CODE, DATA e BSS caíram, respectivamente, nas regiões `00401000-00402000 r-xp` e `00404000-00405000 rw-p` de `/tmp/seg-host`; STACK caiu em `7ffd3f86b000-7ffd3f88d000 rw-p [stack]`.

No convidado, as linhas relevantes de `/proc/97/maps` foram:

```text
08048000-08049000 r--p ... /usr/bin/seg
08049000-0804a000 r-xp ... /usr/bin/seg
0804b000-0804c000 r--p ... /usr/bin/seg
0804c000-0804d000 rw-p ... /usr/bin/seg
b7f1c000-b7f1f000 r--p ... [vvar]
b7f1f000-b7f21000 r-xp ... [vdso]
bf9a8000-bf9c9000 rw-p ... [stack]
```

O PID 97 tinha 19 VMAs. O módulo carregou com `insmod`, encontrou o mesmo conjunto de intervalos de `/proc/97/maps`, reportou os limites `code=0x8048000-0x8049280`, `data=0x804befc-0x804c00c` e `stack=0xbf9c72a0`, e foi removido com `rmmod` (`mem_exp: unloaded`). A saída completa do módulo foi:

```text
mem_exp: seg[97], 19 VMAs
mem_exp: VMA 1: 0x8048000-0x8049000
mem_exp: VMA 2: 0x8049000-0x804a000
mem_exp: VMA 3: 0x804a000-0x804b000
mem_exp: VMA 4: 0x804b000-0x804c000
mem_exp: VMA 5: 0x804c000-0x804d000
mem_exp: VMA 6: 0xb7e85000-0xb7e96000
mem_exp: VMA 7: 0xb7e96000-0xb7edd000
mem_exp: VMA 8: 0xb7edd000-0xb7f02000
mem_exp: VMA 9: 0xb7f02000-0xb7f03000
mem_exp: VMA 10: 0xb7f03000-0xb7f04000
mem_exp: VMA 11: 0xb7f04000-0xb7f1c000
mem_exp: VMA 12: 0xb7f1c000-0xb7f1f000
mem_exp: VMA 13: 0xb7f1f000-0xb7f21000
mem_exp: VMA 14: 0xb7f21000-0xb7f23000
mem_exp: VMA 15: 0xb7f23000-0xb7f27000
mem_exp: VMA 16: 0xb7f27000-0xb7f29000
mem_exp: VMA 17: 0xb7f29000-0xb7f2a000
mem_exp: VMA 18: 0xb7f2a000-0xb7f2b000
mem_exp: VMA 19: 0xbf9a8000-0xbf9c9000
mem_exp: code=0x8048000-0x8049280 data=0x804befc-0x804c00c stack=0xbf9c72a0
mem_exp: unloaded
```

## Análise dos resultados

- DATA (`0x804c008`) está dentro de `data=0x804befc-0x804c00c`; BSS (`0x804c034`) está além de `mm->end_data`, mas ambos pertencem à VMA gravável `0x804c000-0x804d000`. Isso demonstra por que os limites lógicos reportados em `mm_struct` e as VMAs alinhadas por página não são a mesma coisa.
- CODE (`0x80491ac`) cai na VMA executável `0x8049000-0x804a000` e também dentro do intervalo de código do `mm_struct`. `mm->start_code` começa em `0x8048000`, que inclui uma página do ELF mapeada somente para leitura; logo, o intervalo de código não deve ser interpretado como uma VMA única de permissão `r-x`.
- O endereço local STACK (`0xbf9c71fc`) e `mm->start_stack` (`0xbf9c72a0`) são diferentes, como esperado: o campo do kernel indica uma posição de referência/limite da stack, não o endereço daquela variável local. Ambos caem na VMA `[stack]`.
- O módulo e `/proc/<pid>/maps` concordaram nos 19 intervalos do convidado. O módulo informa metadados internos (limites de código/dados e lista de VMAs), enquanto `maps` também associa permissões, arquivos e offsets, oferecendo contexto que o módulo não imprime.
- O host e o convidado são ambos Linux; o contraste observado é de arquitetura (x86_64 versus i686), versão e libc, não uma comparação entre sistemas operacionais. As diferenças nos números absolutos são esperadas e não demonstram superioridade de um gerenciador de memória.

O build do módulo terminou com sucesso; o GCC 10.3 emitiu avisos não fatais de atributos nas macros `module_init`/`module_exit` do kernel 4.13.9. O kernel aceitou o módulo, marcou aquela inicialização como “tainted” por ser um módulo externo, e o descarregou normalmente. QEMU encerrou com `poweroff` e código 0; `e2fsck -fn` não encontrou erros no rootfs reconstruído.

Durante o boot também apareceram mensagens já presentes na imagem sobre rede desativada (`Configuring host communication`) e `/etc/init.d/S50hello` não encontrar `/usr/bin/hello`. Elas não impediram o login, a execução do teste nem a carga/remoção do módulo e não foram alteradas nesta tarefa.

## Conclusão e limite frente a T4

O teste confirma, no Linux 4.13.9 i686, que endereços observados pelo programa pertencem às regiões previstas e que o módulo e `/proc` descrevem intervalos de VMA consistentes. Ele também evidencia que BSS pode compartilhar uma VMA com dados inicializados e que limites de `mm_struct` não equivalem diretamente a mapeamentos por página.

Isto **não completa sozinho o trabalho T4**: ainda falta investigar e medir um segundo sistema operacional e executar uma investigação prática adicional comparável, como a proposta de memória anônima versus mapeamento de arquivo. As recomendações de fontes e metodologia acima são um roteiro; não são resultados empíricos de FreeBSD.
