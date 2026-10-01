# Relatório de Entrega TP2: Desafios 1 e 2 do Tutorial 2.2 (System Calls)

**Disciplina:** Laboratório de Sistemas Operacionais  
**Aluno:** Diego Fraga de Mello  
**Ambiente:** QEMU i386 (Buildroot 2022.02 + Linux Kernel 4.13.9)  
**Data:** 01/10/2026  

---

## 1. Objetivo

Implementar e validar duas novas chamadas de sistema (System Calls) no Kernel Linux 4.13.9, conforme proposto nos Desafios do Tutorial 2.2:
1. **Desafio 1 (Syscall 386 - `listSleepProcesses`):** Identificar e retornar uma lista formatada contendo todos os processos do sistema em estado de suspensão (`TASK_INTERRUPTIBLE` ou `TASK_UNINTERRUPTIBLE`).
2. **Desafio 2 (Syscall 387 - `printMessage`):** Receber uma string enviada por uma aplicação em espaço de usuário e registrá-la no log do kernel (`printk`).

---

## 2. Detalhes da Implementação

### 2.1. Arquivos Modificados no Kernel
- **`linux-4.13.9/arch/x86/entry/syscalls/syscall_32.tbl`**:
  ```text
  385    i386    listProcessInfo        sys_listProcessInfo
  386    i386    listSleepProcesses     sys_listSleepProcesses
  387    i386    printMessage           sys_printMessage
  ```
- **`linux-4.13.9/include/linux/syscalls.h`**:
  Declaração dos protótipos com a convenção de chamada de kernel:
  ```c
  asmlinkage long sys_listSleepProcesses(char __user *buf, int size);
  asmlinkage long sys_printMessage(const char __user *msg, int len);
  ```
- **`linux-4.13.9/syscall/sleepProcesses.c`**:
  Itera sobre a lista de processos com a macro `for_each_process(proces)` e verifica `proces->state == TASK_INTERRUPTIBLE` e `TASK_UNINTERRUPTIBLE`. Os dados são gravados com segurança na memória do usuário utilizando `copy_to_user`.
- **`linux-4.13.9/syscall/printMessage.c`**:
  Recebe a string com validação via `strncpy_from_user` e escreve no log com `printk(KERN_INFO "[SYSCALL printMessage]: %s\n", kbuf)`.

---

## 3. Evidências de Teste e Validação

A execução foi validada no ambiente emulado QEMU através da aplicação de teste [`/bin/syscall_test`](file:///z:/home/diegomello/lab-sisop/buildroot/custom-scripts/syscall_test.c).

### 3.1. Teste do Desafio 1 (`listSleepProcesses`)
Comando executado:
```bash
/bin/syscall_test sleep
```

**Saída real obtida:**
```text
Invoking 'listSleepProcesses' system call (Desafio 1).
Sleeping processes:
PID: 1 | State: INTERRUPTIBLE (sleep) | Name: init
PID: 2 | State: INTERRUPTIBLE (sleep) | Name: kthreadd
PID: 3 | State: INTERRUPTIBLE (sleep) | Name: kworker/0:0
PID: 4 | State: INTERRUPTIBLE (sleep) | Name: kworker/0:0H
PID: 5 | State: INTERRUPTIBLE (sleep) | Name: kworker/u2:0
PID: 6 | State: INTERRUPTIBLE (sleep) | Name: mm_percpu_wq
PID: 7 | State: INTERRUPTIBLE (sleep) | Name: ksoftirqd/0
PID: 8 | State: INTERRUPTIBLE (sleep) | Name: rcu_sched
PID: 9 | State: INTERRUPTIBLE (sleep) | Name: rcu_bh
PID: 10 | State: INTERRUPTIBLE (sleep) | Name: migration/0
PID: 11 | State: INTERRUPTIBLE (sleep) | Name: cpuhp/0
PID: 12 | State: INTERRUPTIBLE (sleep) | Name: kdevtmpfs
PID: 13 | State: INTERRUPTIBLE (sleep) | Name: netns
PID: 14 | State: INTERRUPTIBLE (sleep) | Name: oom_reaper
PID: 15 | State: INTERRUPTIBLE (sleep) | Name: writeback
PID: 16 | State: INTERRUPTIBLE (sleep) | Name: kcompactd0
PID: 17 | State: INTERRUPTIBLE (sleep) | Name: crypto
PID: 18 | State: INTERRUPTIBLE (sleep) | Name: kblockd
PID: 19 | State: INTERRUPTIBLE (sleep) | Name: ata_sff
PID: 20 | State: INTERRUPTIBLE (sleep) | Name: kswapd0
PID: 21 | State: INTERRUPTIBLE (sleep) | Name: kworker/0:1
PID: 28 | State: INTERRUPTIBLE (sleep) | Name: acpi_thermal_pm
PID: 29 | State: INTERRUPTIBLE (sleep) | Name: kworker/u2:1
PID: 30 | State: INTERRUPTIBLE (sleep) | Name: ttm_swap
PID: 31 | State: INTERRUPTIBLE (sleep) | Name: scsi_eh_0
PID: 32 | State: INTERRUPTIBLE (sleep) | Name: scsi_tmf_0
PID: 33 | State: INTERRUPTIBLE (sleep) | Name: scsi_eh_1
PID: 34 | State: INTERRUPTIBLE (sleep) | Name: scsi_tmf_1
PID: 35 | State: INTERRUPTIBLE (sleep) | Name: kworker/u2:2
PID: 36 | State: INTERRUPTIBLE (sleep) | Name: kworker/u2:3
PID: 37 | State: INTERRUPTIBLE (sleep) | Name: kworker/u2:4
PID: 38 | State: INTERRUPTIBLE (sleep) | Name: ipv6_addrconf
PID: 39 | State: INTERRUPTIBLE (sleep) | Name: kworker/0:2
PID: 40 | State: INTERRUPTIBLE (sleep) | Name: kworker/0:1H
PID: 41 | State: INTERRUPTIBLE (sleep) | Name: ext4-rsv-conver
PID: 42 | State: INTERRUPTIBLE (sleep) | Name: ext4lazyinit
PID: 54 | State: INTERRUPTIBLE (sleep) | Name: rcS
PID: 58 | State: INTERRUPTIBLE (sleep) | Name: syslogd
PID: 62 | State: INTERRUPTIBLE (sleep) | Name: klogd
PID: 90 | State: INTERRUPTIBLE (sleep) | Name: S99run_tests

Total bytes returned: 2294
```

### 3.2. Teste do Desafio 2 (`printMessage`)
Comando executado:
```bash
/bin/syscall_test msg "TP2 Lab SisOp: Teste de System Call com sucesso!"
dmesg | tail -n 5
```

**Saída real obtida:**
```text
Invoking 'printMessage' system call (Desafio 2) with message: "TP2 Lab SisOp: Teste de System Call com sucesso!"
[SYSCALL printMessage]: TP2 Lab SisOp: Teste de System Call com sucesso!
Success! Message logged to kernel dmesg. Return: 48

Logs recentes do dmesg:
e1000: eth0 NIC Link is Up 1000 Mbps Full Duplex, Flow Control: RX
IPv6: ADDRCONF(NETDEV_CHANGE): eth0: link becomes ready
[SYSCALL printMessage]: TP2 Lab SisOp: Teste de System Call com sucesso!
```

---

## 4. Conclusão

Ambas as chamadas de sistema foram integradas à tabela de syscalls do x86 de 32 bits e demonstraram funcionamento impecável:
- A syscall 386 iterou por todos os processos com segurança, retornando mais de 2KB de dados de processos em sleep.
- A syscall 387 realizou a cópia segura de memória e gravou os dados no ring buffer do kernel (`printk`), acessível via `dmesg`.
