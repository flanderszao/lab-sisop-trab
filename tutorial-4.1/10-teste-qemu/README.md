# Teste de ferramentas de memória no QEMU

## Objetivo

Validar no convidado QEMU as ferramentas de observação descritas no Tutorial 4.1, sem pressionar memória nem alterar configurações do kernel.

## Ambiente

- QEMU 6.2.0; kernel Linux 4.13.9; arquitetura i686.
- 512 MiB de RAM virtual; sem swap; sem interface de rede.
- procps-ng 3.3.17 fornece `vmstat` e `slabtop`; htop 3.1.2 é um pacote separado. `free` e `top` do BusyBox continuam disponíveis.
- Rootfs Buildroot. A configuração persistente e a compilação estão descritas no guia [Buildroot/QEMU](../09-buildroot-qemu/README.md).

Comando QEMU equivalente:

```sh
buildroot/output/host/bin/qemu-system-i386 \
  -M pc -m 512M \
  -kernel buildroot/output/images/bzImage \
  -drive file=buildroot/output/images/rootfs.ext2,if=virtio,format=raw \
  -append "rootwait root=/dev/vda console=ttyS0" \
  -serial stdio -monitor none -display none
```

## Casos e resultados

| Caso | Critério | Resultado |
|---|---|---|
| Inicialização | O convidado chega ao shell e informa Linux 4.13.9 | PASS |
| `free` e `/proc/meminfo` | RAM e swap são reportadas | PASS |
| `vmstat -s` | Totais de memória/swap são exibidos | PASS após instalar procps-ng |
| `top` | Lista de processos e resumo de memória são mostrados | PASS |
| Buddy/slab | `/proc/buddyinfo`, `/proc/slabinfo` e `slabtop -o` são consultáveis | PASS |
| `htop --version` | A versão do htop é reportada | PASS |
| Overcommit e pilha | Valores atuais são lidos sem alterá-los | PASS na coleta inicial |

O teste verifica disponibilidade e observabilidade no estado ocioso, não comportamento sob pressão. Não foram executados alocadores de memória, mudanças em `sysctl`, nem estouro de pilha.

## Comandos da bateria

```sh
free -h
vmstat -s
slabtop -o
htop --version
top -b -n 1
```

Na coleta inicial também foram consultados `/proc/meminfo`, `/proc/vmstat`, `/proc/buddyinfo`, `/proc/slabinfo`, `vm.overcommit_*` e `ulimit -Ss`.

## Respostas observadas no QEMU

Saída serial da execução após instalar procps-ng e htop, com os prompts do shell omitidos:

```text
free -h:
               total        used        free      shared  buff/cache   available
Mem:           499Mi       7.0Mi       490Mi       0.0Ki       1.0Mi       485Mi
Swap:             0B          0B          0B

vmstat -s:
       511408 K total memory
         7408 K used memory
         1896 K active memory
          248 K inactive memory
       502020 K free memory
          256 K buffer memory
         1724 K swap cache
            0 K total swap
            0 K used swap
            0 K free swap
           77 non-nice user cpu ticks
            0 nice user cpu ticks

slabtop -o:
 Active / Total Objects (% used)    : 26697 / 26697 (100.0%)
 Active / Total Slabs (% used)      : 628 / 628 (100.0%)
 Active / Total Caches (% used)     : 50 / 84 (59.5%)
 Active / Total Size (% used)       : 2972.70K / 2972.70K (100.0%)
 Minimum / Average / Maximum Object : 0.01K / 0.11K / 8.00K

htop --version:
htop 3.1.2

top:
top - 06:41:37 up 0 min,  1 user,  load average: 0.00, 0.00, 0.00
Tasks:  40 total,   1 running,  39 sleeping,   0 stopped,   0 zombie
%Cpu0  :  23.5/0.0    24[||        ]
GiB Mem :  3.0/0.5      [          ]
GiB Swap:  0.0/0.0      [          ]
  PID USER      PR  NI    VIRT    RES  %CPU  %MEM     TIME+ S COMMAND
```

A coleta inicial de `/proc/meminfo` reportou `MemTotal: 511376 kB`, `MemAvailable: 496684 kB` e `SwapTotal: 0 kB`. Os valores são fotografias do convidado recém-iniciado e podem variar entre boots.

## Interpretação

O `free` reportou cerca de 499 MiB totais e 485 MiB disponíveis; não há swap configurada. O `vmstat -s` e o `slabtop -o` agora funcionam dentro do convidado. `htop` é um pacote próprio, não um applet BusyBox. As amostras de `top`/`slabtop` ocorreram em repouso e não demonstram pressão de memória nem comportamento de OOM.

O convidado foi encerrado com `sync; poweroff` e QEMU retornou código 0. O rootfs foi verificado offline com `e2fsck -fn`.
