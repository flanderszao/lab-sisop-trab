# Atividade 9 — Buildroot e QEMU

## Objetivo

Executar os experimentos na distribuição Linux emulada indicada pelo Tutorial 4.1 e documentar um ambiente reproduzível.

## Estado conhecido neste repositório

O arquivo `buildroot/.config` presente no checkout seleciona QEMU x86 e um kernel Linux 4.13.9. A configuração pode ser antiga e não representa necessariamente a configuração atual de uma distribuição Linux instalada. O guia de execução correspondente está em `buildroot/board/qemu/x86/readme.txt`.

O `.config` seleciona `board/qemu/x86/linux.config` para o kernel 4.13.9, pois o defconfig anteriormente indicado (`qemu_x86_custom`) não existe no código-fonte extraído. Também habilita procps-ng e htop para disponibilizar as ferramentas ausentes na imagem mínima.

## Procedimento

1. Confirme se a imagem já foi compilada e está disponível em `buildroot/output/images/`. O diretório `output/` é ignorado pelo Git e pode não existir.
2. Se precisar compilar, leia a documentação da versão local do Buildroot, confirme os pré-requisitos e o espaço disponível antes de iniciar `make`. Uma compilação pode baixar dependências e consumir bastante espaço/tempo.
3. Na pasta `buildroot`, use o comando de execução documentado em `board/qemu/x86/readme.txt`, ajustando o caminho relativo a partir dessa pasta e definindo uma quantidade fixa de memória do convidado (`-m 512M`, por exemplo). Confirme que kernel e rootfs indicados existem antes de iniciar.
4. Use uma cópia descartável/snapshot para os ensaios com OOM ou sysctl. Não exponha diretórios do host nem compartilhe recursos importantes com a VM.
5. Dentro do convidado, anote `uname -a`, arquitetura, RAM/swap, ferramentas disponíveis e parâmetros de overcommit. Valide primeiro apenas os comandos de observação.
6. Ao terminar, desligue o convidado normalmente e guarde as saídas junto com a configuração usada.

O exemplo do `readme.txt` de QEMU é:

```sh
qemu-system-i386 -M pc -m 512M \
  -kernel output/images/bzImage \
  -drive file=output/images/rootfs.ext2,if=virtio,format=raw \
  -append "rootwait root=/dev/vda console=tty1 console=ttyS0" \
  -serial stdio -net nic,model=virtio -net user
```

Esse comando pressupõe imagens x86 com esses nomes e a execução a partir do diretório Buildroot. A opção `-m 512M` fixa a RAM virtual para o ensaio; ela não limita a swap configurada dentro do convidado. Ajuste somente após confirmar os artefatos e a arquitetura reais.

## Boot e coleta realizados

Com as imagens geradas, QEMU 6.2.0 inicializou o kernel Linux 4.13.9 e o rootfs com 512 MiB de RAM virtual, sem rede e com console serial. Foram consultados `uname -a`, `/proc/meminfo`, `free -m`, `/proc/vmstat`, `/proc/buddyinfo`, `/proc/slabinfo`, `ulimit -Ss`, `top` e parâmetros somente leitura de overcommit; após adicionar os pacotes, também `vmstat -s`, `slabtop -o` e `htop --version`. O roteiro e as respostas estão no [teste de memória no QEMU](../10-teste-qemu/README.md). Depois, `sync; poweroff` encerrou o convidado com exit 0; o rootfs foi verificado offline e passou em `e2fsck -fn`.

Esta imagem disponibiliza `vmstat` via procps-ng e continua expondo `/proc/vmstat`. A VM reportou zero swap; assim, essa execução não testa paginação para swap nem OOM.

## Reprodutibilidade

Inclua no relatório: hash/versão de Buildroot e kernel, configuração usada, comando QEMU, memória e swap, ferramentas disponíveis, data/hora e carga de fundo. Não compare resultados do kernel 4.13.9 da imagem com uma versão moderna sem tratar a diferença de versão como variável experimental.
