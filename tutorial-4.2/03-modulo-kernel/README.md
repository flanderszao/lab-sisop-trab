# Etapa 3 — módulo de kernel

## Objetivo

Ler, no convidado de teste, os intervalos de VMA e os limites de código/dados/pilha mantidos no `mm_struct` para o PID do programa da [etapa C](../02-programa-c/README.md).

## Por que o módulo difere do exemplo do tutorial

O exemplo didático percorre `for_each_process` e acessa `task->mm` e `mm->mmap` diretamente. Esta versão recebe o PID diretamente, mantém referências ao `task_struct`/`mm_struct` e usa `mmap_sem` em leitura ao percorrer VMAs. Isso evita um acesso sem proteção durante uma mudança concorrente do mapa. Ainda assim, trata-se de código interno específico para Linux 4.13.9; não carregue em outro kernel sem adaptar e rever as APIs.

O código está em [`mem_exp.c`](mem_exp.c), com regras de compilação em [`Makefile`](Makefile).

## Compilar

Com o Buildroot e kernel 4.13.9 já compilados:

```sh
make -C tutorial-4.2/03-modulo-kernel
```

Copie o módulo e o programa de usuário para o rootfs descartável e regenere a imagem:

```sh
install -D -m 0644 tutorial-4.2/03-modulo-kernel/mem_exp.ko \
  buildroot/output/target/lib/modules/4.13.9/extra/mem_exp.ko
install -D -m 0755 /tmp/seg-qemu \
  buildroot/output/target/usr/bin/seg
make -C buildroot -j2
```

Confirme o `vermagic` do módulo e a versão do kernel antes de carregá-lo. Um módulo incompatível pode ser recusado ou comprometer o kernel; faça esse teste apenas no QEMU descartável.

## Testar dentro do QEMU

No convidado, como root:

```sh
/usr/bin/seg >/tmp/seg.out &
pid=$!
sleep 1
cat /tmp/seg.out
insmod /lib/modules/4.13.9/extra/mem_exp.ko pid="$pid"
dmesg | tail -n 30
rmmod mem_exp
kill "$pid"
```

Compare os intervalos mostrados pelo módulo com os endereços do processo e com `/proc/<pid>/maps`. Sempre remova o módulo após a coleta. Se a carga falhar, guarde a mensagem do kernel e não tente forçar a inserção.
