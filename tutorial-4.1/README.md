# Tutorial 4.1 — guias por atividade

Cada subdiretório tem um README independente para uma atividade do tutorial. As instruções são voltadas à distribuição Linux executada no Buildroot/QEMU, mas as ferramentas disponíveis dependem da imagem e da versão do sistema.

## Guias

1. [`free`](01-free/README.md) — visão geral de RAM e swap.
2. [`/proc/meminfo`](02-meminfo/README.md) — contadores detalhados do kernel.
3. [`vmstat`](03-vmstat/README.md) — memória, paginação, swap e atividade do sistema.
4. [`top` e `htop`](04-top-htop/README.md) — uso de memória por processo.
5. [Alocadores do kernel](05-kernel-allocators/README.md) — páginas, buddy, `kmalloc`, `vmalloc` e slab.
6. [Experimentos de alocação/OOM](06-oom-experiments/README.md) — efeitos de reservar e tocar memória.
7. [Configuração de overcommit](07-overcommit/README.md) — política e restauração dos parâmetros.
8. [Limite de pilha](08-stack/README.md) — `ulimit` e `RLIMIT_STACK`.
9. [Buildroot e QEMU](09-buildroot-qemu/README.md) — ambiente indicado na atividade.
10. [Teste de memória no QEMU](10-teste-qemu/README.md) — roteiro executado e respostas do convidado.

A análise e a tabela para registrar observações estão em [`tutorial 4.1 resultados.md`](../tutorial%204.1%20resultados.md). Os valores de exemplo do tutorial original não são medições deste repositório.

> **Segurança:** consultas aos contadores são somente leitura. Testes de pressão de memória e mudanças em `vm.overcommit_*` devem ocorrer somente em uma VM descartável e recuperável, nunca no host ou numa máquina com dados importantes.
