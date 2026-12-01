# Etapa 2 — programa C e endereços

## Objetivo

Imprimir endereços representativos de dados inicializados, BSS, código e pilha, primeiro no host e depois no Linux i686 do QEMU.

O [programa `seg.c`](seg.c) mantém o processo vivo após imprimir PID e endereços para permitir inspecionar `/proc/<pid>/maps`. Ele usa `pause()` até receber um sinal, em vez de um loop que consome CPU.

## Compilação

No host:

```sh
gcc -O0 -fno-pie -no-pie tutorial-4.2/02-programa-c/seg.c -o /tmp/seg-host
```

Para o convidado i686/uClibc:

```sh
buildroot/output/host/bin/i686-buildroot-linux-uclibc-gcc \
  -O0 -fno-pie -no-pie \
  tutorial-4.2/02-programa-c/seg.c -o /tmp/seg-qemu
```

`-no-pie` deixa código/dados do executável mais fáceis de correlacionar com o mapa neste ensaio; não desativa ASLR para pilha, bibliotecas ou todas as outras regiões. Para observar a variação do ASLR, compile uma variante PIE e compare execuções, registrando as opções usadas.

## Execução e captura

No host, execute ` /tmp/seg-host > /tmp/seg-host.txt &`, leia o arquivo e consulte `cat /proc/<PID>/maps`, usando o PID impresso pelo programa. Finalize somente o PID deste teste com `kill <PID>`.

No QEMU, copie `/tmp/seg-qemu` para a imagem conforme o procedimento da [etapa do módulo](../03-modulo-kernel/README.md), execute-o em background e inspecione `/proc/<PID>/maps` antes de encerrar o processo.

## Interpretação

Os endereços impressos são amostras dentro de regiões, não limites completos de segmentos. Use as permissões e intervalos em `maps` para identificar a VMA que contém cada endereço. Compare primeiro dentro da mesma arquitetura; host x86_64 e convidado i686 têm larguras de ponteiro, layouts e bibliotecas diferentes, então os endereços absolutos não são comparáveis como medida de desempenho.
