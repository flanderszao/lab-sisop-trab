# Trabalho Prático 2: Escalonador de Disco SSTF no Linux Kernel

**Disciplina:** Laboratório de Sistemas Operacionais (CC) - PUCRS  
**Professor:** Miguel Xavier  
**Aluno:** Diego Fraga de Mello  
**Ambiente:** QEMU i386 (Buildroot 2022.02 + Linux Kernel 4.13.9)  

---

## 1. Conteúdo Deste Pacote de Entrega

1. **`sstf-iosched.c`**: Código-fonte do escalonador SSTF para a camada de I/O de blocos do Linux Kernel 4.13.9, estendendo o esqueleto do professor (`miguelxvr/sstf-iosched-skeleton`) com o rastreamento de `head_pos` e seleção por distância mínima de seek ($|\text{pos} - \text{head\_pos}|$). Emite logs padronizados `[SSTF] add <R/W> <sector>` e `[SSTF] dsp <R/W> <sector>`.
2. **`sector_read.c`**: Aplicação de teste em espaço de usuário para acesso direto (raw) ao disco `/dev/sdb`, contendo o teste concorrente com `fork()` e a reprodução do conjunto oficial de 50 setores do PDF.
3. **`Makefile`**: Makefile para compilação do módulo e do utilitário `sector_read`.
4. **`sstf_kernel.patch`**: Patch consolidado para integrar o escalonador diretamente à árvore do kernel Linux em `block/`.
5. **`relatorio_tp2_escalonador_sstf.pdf`**: Relatório em PDF rigorosamente formatado em **no máximo uma página (duas colunas)**, contendo descrição, gráficos das ordens de chegada e atendimento, comparação numérica do deslocamento em setores e referências bibliográficas.
6. **`grafico_sstf_comparativo.png`**: Imagem em alta resolução dos gráficos comparativos de chegada (FIFO) vs atendimento (SSTF).

---

## 2. Instruções de Compilação

### Opção A: Como Módulo de Kernel (.ko)
No ambiente com as ferramentas cruzadas do Buildroot:
```bash
make
```

### Opção B: Integrado como Builtin no Kernel Linux
Aplicar o patch na raiz do kernel e compilar:
```bash
cd linux-4.13.9
patch -p1 < sstf_kernel.patch
make bzImage -j$(nproc)
```

---

## 3. Instruções de Execução e Demonstração no QEMU

1. Iniciar o QEMU com o disco secundário anexado (`-drive file=sdb.bin,if=ide,format=raw` como `/dev/sdb`):
   ```bash
   cd ~/lab-sisop
   bash run_qemu.sh
   ```

2. No terminal do sistema emulado, verificar e ativar o escalonador SSTF no disco `/dev/sdb`:
   ```bash
   # Visualizar escalonadores disponíveis
   cat /sys/block/sdb/queue/scheduler

   # Ativar a política SSTF
   echo sstf > /sys/block/sdb/queue/scheduler

   # Confirmar ativação (deve exibir: noop [sstf] cfq)
   cat /sys/block/sdb/queue/scheduler
   ```

3. Executar os testes de carga e benchmark:
   ```bash
   # Executar o trace dos 50 setores do benchmark oficial
   sector_read trace

   # Executar o teste de estresse concorrente com múltiplos processos filhos (fork)
   sector_read stress
   ```

4. Verificar a reordenação e os deslocamentos pelo log do kernel:
   ```bash
   dmesg | grep "\[SSTF\]" | tail -n 30
   ```

---

## 4. Resultados Sintéticos

- **Deslocamento Ordem de Chegada (FIFO/NOOP):** 37.074.272 setores
- **Deslocamento Atendimento SSTF (Carga Concorrente):** 7.571.176 setores (**-79,57%**)
- **Deslocamento Atendimento SSTF (Ideal Fila Completa):** 2.775.384 setores (**-92,51%**)
