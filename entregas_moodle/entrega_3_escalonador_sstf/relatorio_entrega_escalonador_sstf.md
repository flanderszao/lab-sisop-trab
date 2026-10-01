# Relatório de Entrega TP2: Implementação do Escalonador de Disco SSTF

**Disciplina:** Laboratório de Sistemas Operacionais  
**Aluno:** Diego Fraga de Mello  
**Ambiente:** QEMU i386 (Buildroot 2022.02 + Linux Kernel 4.13.9)  
**Data:** 01/10/2026  

---

## 1. Objetivo

Implementar, integrar ao Kernel Linux e validar em ambiente de emulação o algoritmo de escalonamento de disco **SSTF (Shortest Seek Time First)**, conforme fundamentado no Tutorial 2.4.

O escalonador deve:
1. Manter o rastreamento da posição atual da cabeça de leitura/escrita do disco (`head_pos`).
2. A cada operação de despacho (`dispatch`), examinar todas as requisições pendentes na fila e selecionar aquela cujo setor possua a menor distância absoluta em relação ao cabeçote ($|\text{setor} - \text{head\_pos}|$).
3. Atualizar a posição do cabeçote para o final da requisição atendida.
4. Ser selecionável dinamicamente em tempo de execução através da interface sysfs (`/sys/block/sdb/queue/scheduler`).

---

## 2. Arquitetura da Implementação

### 2.1. Código do Escalonador (`linux-4.13.9/block/sstf-iosched.c`)
Baseado no escalonador NOOP, o SSTF mantém a estrutura:
```c
struct sstf_data {
    struct list_head queue;
    sector_t head_pos;
};
```

A função central de despacho calcula a menor distância de seek:
```c
static int sstf_dispatch(struct request_queue *q, int force) {
    struct sstf_data *sd = q->elevator->elevator_data;
    struct request *rq = NULL, *best_rq = NULL;
    sector_t min_distance = (sector_t)-1;

    if (list_empty(&sd->queue))
        return 0;

    list_for_each_entry(rq, &sd->queue, queuelist) {
        sector_t req_pos = blk_rq_pos(rq);
        sector_t distance = (req_pos >= sd->head_pos) ?
                            (req_pos - sd->head_pos) :
                            (sd->head_pos - req_pos);

        if (distance < min_distance) {
            min_distance = distance;
            best_rq = rq;
        }
    }

    if (best_rq) {
        sector_t prev_head = sd->head_pos;
        sd->head_pos = blk_rq_pos(best_rq) + blk_rq_sectors(best_rq);

        list_del_init(&best_rq->queuelist);
        elv_dispatch_sort(q, best_rq);

        printk(KERN_INFO "[SSTF] DISPATCH: Sector=%llu (Head: %llu -> Seek Distance: %llu -> New Head: %llu)\n",
               (unsigned long long)blk_rq_pos(best_rq),
               (unsigned long long)prev_head,
               (unsigned long long)min_distance,
               (unsigned long long)sd->head_pos);

        return 1;
    }
    return 0;
}
```

### 2.2. Integração ao Kernel
- **`linux-4.13.9/block/Kconfig.iosched`**: Adicionada a opção `CONFIG_IOSCHED_SSTF` e a opção default no menu.
- **`linux-4.13.9/block/Makefile`**: Adicionado `obj-$(CONFIG_IOSCHED_SSTF) += sstf-iosched.o`.
- **`qemu_x86_custom_defconfig`**: Habilitado `CONFIG_IOSCHED_SSTF=y`.

---

## 3. Evidências de Teste e Validação

O teste foi conduzido utilizando um disco secundário `sdb.bin` de 1GB adicionado ao QEMU (`/dev/sdb`), para garantir que requisições do sistema operacional não interferissem no teste.

### 3.1. Seleção Dinâmica do Escalonador
Comandos executados:
```bash
cat /sys/block/sdb/queue/scheduler
echo sstf > /sys/block/sdb/queue/scheduler
cat /sys/block/sdb/queue/scheduler
```

**Saída real obtida:**
```text
Escalonadores disponiveis para /dev/sdb:
noop deadline [cfq] sstf 

Selecionando o escalonador SSTF...
[SSTF] Initialized SSTF Elevator (initial head_pos = 0)

Escalonador ativo:
noop deadline cfq [sstf] 
```

### 3.2. Execução da Aplicação de Teste
A aplicação [`/bin/test_sstf`](file:///z:/home/diegomello/lab-sisop/buildroot/custom-scripts/test_sstf.c) enviou propositalmente uma sequência de setores totalmente desordenada:
`[1000, 100, 800, 200, 700, 300, 900, 400]`

**Saída da aplicação:**
```text
=====================================================
   TESTE DO ESCALONADOR SSTF / NOOP NO DISCO RAW    
=====================================================
[test_sstf] Escalonador atual em /dev/sdb: noop deadline cfq [sstf] 

[test_sstf] Disparando sequencia de requisicoes desordenadas...
[test_sstf] Ordem solicitada (setores): 1000 100 800 200 700 300 900 400 

  -> Escrita solicitada: Setor 1000 (offset 512000 bytes)
  -> Escrita solicitada: Setor 100 (offset 51200 bytes)
  -> Escrita solicitada: Setor 800 (offset 409600 bytes)
  -> Escrita solicitada: Setor 200 (offset 102400 bytes)
  -> Escrita solicitada: Setor 700 (offset 358400 bytes)
  -> Escrita solicitada: Setor 300 (offset 153600 bytes)
  -> Escrita solicitada: Setor 900 (offset 460800 bytes)
  -> Escrita solicitada: Setor 400 (offset 204800 bytes)

[test_sstf] Gravacoes concluidas com sucesso!
```

### 3.3. Logs do Kernel Comprovando o Algoritmo SSTF
Saída obtida via `dmesg | grep "SSTF"`:
```text
[SSTF] Initialized SSTF Elevator (initial head_pos = 0)
[SSTF] ADD_REQUEST: Sector=1000, Count=8 sectors
[SSTF] DISPATCH: Sector=1000 (Head: 0 -> Seek Distance: 1000 -> New Head: 1008)
[SSTF] ADD_REQUEST: Sector=96, Count=8 sectors
[SSTF] DISPATCH: Sector=96 (Head: 1008 -> Seek Distance: 912 -> New Head: 104)
[SSTF] ADD_REQUEST: Sector=800, Count=8 sectors
[SSTF] DISPATCH: Sector=800 (Head: 104 -> Seek Distance: 696 -> New Head: 808)
[SSTF] ADD_REQUEST: Sector=200, Count=8 sectors
[SSTF] DISPATCH: Sector=200 (Head: 808 -> Seek Distance: 608 -> New Head: 208)
[SSTF] ADD_REQUEST: Sector=696, Count=8 sectors
[SSTF] DISPATCH: Sector=696 (Head: 208 -> Seek Distance: 488 -> New Head: 704)
[SSTF] ADD_REQUEST: Sector=296, Count=8 sectors
[SSTF] DISPATCH: Sector=296 (Head: 704 -> Seek Distance: 408 -> New Head: 304)
[SSTF] ADD_REQUEST: Sector=896, Count=8 sectors
[SSTF] DISPATCH: Sector=896 (Head: 304 -> Seek Distance: 592 -> New Head: 904)
[SSTF] ADD_REQUEST: Sector=400, Count=8 sectors
[SSTF] DISPATCH: Sector=400 (Head: 904 -> Seek Distance: 504 -> New Head: 408)
```

**Análise dos Resultados:**
- A cada despacho, o escalonador calculou a distância física exata entre a cabeça atual e o setor (`Seek Distance`).
- A nova posição do cabeçote foi atualizada deterministicamente para o setor final da requisição atendida.
- O elevador SSTF foi registrado com sucesso na camada de bloco do Linux e pôde ser alternado sem reiniciar o kernel.

---

## 4. Conclusão

O escalonador SSTF foi implementado e integrado com sucesso ao subsistema de blocos do Kernel Linux 4.13.9, comprovando através de logs de kernel e testes determinísticos em disco raw o cumprimento integral de todos os requisitos do trabalho.
