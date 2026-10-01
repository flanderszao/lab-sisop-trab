# 🎓 Guia Completo de Apresentação e Defesa Oral: TP2 (Lab SisOp)

Este documento foi elaborado para preparar você para a apresentação das três entregas do Trabalho Prático 2 (TP2) da disciplina de Laboratório de Sistemas Operacionais (PUCRS), além de fornecer respostas detalhadas e técnicas para possíveis perguntas que o professor possa fazer durante a avaliação.

---

## 📑 Índice
1. [Roteiro de Demonstração Prática (Ao Vivo)](#1-roteiro-de-demonstração-prática-ao-vivo)
2. [Entrega 1: Desafios 1 e 2 do Tutorial 2.2 (System Calls)](#2-entrega-1-desafios-1-e-2-do-tutorial-22-system-calls)
   - [Como Apresentar](#como-apresentar-entrega-1)
   - [Perguntas do Professor e Respostas Conceituais](#perguntas-e-respostas-tutorial-22)
3. [Entrega 2: Desafio do Tutorial 2.3 (Device Driver com Parâmetros)](#3-entrega-2-desafio-do-tutorial-23-device-driver-com-parâmetros)
   - [Como Apresentar](#como-apresentar-entrega-2)
   - [Perguntas do Professor e Respostas Conceituais](#perguntas-e-respostas-tutorial-23)
4. [Entrega 3: Escalonador de Disco SSTF (Tutorial 2.4)](#4-entrega-3-escalonador-de-disco-sstf-tutorial-24)
   - [Como Apresentar](#como-apresentar-entrega-3)
   - [Perguntas do Professor e Respostas Conceituais](#perguntas-e-respostas-tutorial-24)
5. [Dicas Gerais de Postura e Domínio do Código](#5-dicas-gerais-de-postura-e-domínio-do-código)

---

## 1. Roteiro de Demonstração Prática (Ao Vivo)

Se o professor pedir para ver o sistema rodando na hora, siga esta sequência clara e objetiva:

```bash
# 1. No terminal do Host (WSL Ubuntu), inicie o QEMU com o disco raw sdb.bin:
cd ~/lab-sisop
qemu-system-i386 --kernel buildroot/output/images/bzImage \
                 --hda buildroot/output/images/rootfs.ext2 \
                 --hdb sdb.bin \
                 -nographic --append "console=ttyS0 root=/dev/sda"

# 2. Ao fazer login como 'root' (sem senha), demonstre as 3 entregas em sequência:

# --- DEMONSTRAÇÃO 1: SYSCALLS (Tutorial 2.2) ---
syscall_test sleep                      # Mostra processos em sleep (Desafio 1)
syscall_test msg "Mensagem do Usuario"  # Envia string ao kernel (Desafio 2)
dmesg | tail -n 5                       # Comprova a mensagem registrada pelo kernel

# --- DEMONSTRAÇÃO 2: DEVICE DRIVER XTEA COM PARÂMETROS (Tutorial 2.3) ---
modprobe xtea_driver key0="f0e1d2c3" key1="b4a59687" key2="78695a4b" key3="3c2d1e0f"
lsmod                                   # Mostra o módulo carregado
test_xtea_driver                        # Executa o teste de encriptação e decriptação
dmesg | tail -n 10                      # Mostra os logs do driver com a chave inicializada

# --- DEMONSTRAÇÃO 3: ESCALONADOR SSTF (Tutorial 2.4) ---
cat /sys/block/sdb/queue/scheduler      # Mostra que o SSTF está disponível
echo sstf > /sys/block/sdb/queue/scheduler # Ativa o escalonador SSTF
test_sstf                               # Dispara requisições fora de ordem
dmesg | grep "SSTF" | tail -n 15        # Comprova o atendimento pelo menor deslocamento
```

---

## 2. Entrega 1: Desafios 1 e 2 do Tutorial 2.2 (System Calls)

### Como Apresentar (Entrega 1)
> *"Professor, no Tutorial 2.2 implementamos novas chamadas de sistema no Kernel Linux 4.13.9. No Desafio 1, implementamos a syscall `listSleepProcesses` (código 386), que itera sobre a lista de processos do kernel e filtra apenas aqueles em estado de suspensão (`TASK_INTERRUPTIBLE` e `TASK_UNINTERRUPTIBLE`), retornando os dados em um buffer formatado. No Desafio 2, implementamos a syscall `printMessage` (código 387), que recebe uma string em espaço de usuário, valida o ponteiro com `strncpy_from_user` e escreve no log interno do kernel via `printk`."*

### Perguntas e Respostas (Tutorial 2.2)

#### ❓ Pergunta 1: "Qual a diferença entre uma chamada de função comum em C e uma System Call?"
> **Sua Resposta:**  
> *"Uma chamada de função comum em C (`strlen`, `printf`) executa inteiramente em **Espaço de Usuário** (nível de privilégio Ring 3 na arquitetura x86), usando a pilha da própria aplicação. Já uma **System Call** é uma porta de entrada controlada para o **Espaço de Kernel** (Ring 0). Ela força uma transição de contexto através de uma instrução especial (como a interrupção de software `int 0x80` ou instruções `sysenter`/`syscall`). O hardware eleva o nível de privilégio, troca o ponteiro de pilha para a pilha de kernel do processo e salta para a tabela de tratamento de interrupções (`system_call`)."*

#### ❓ Pergunta 2: "Por que não podemos desreferenciar diretamente um ponteiro de usuário dentro do kernel usando `memcpy` ou `strcpy`? Por que usar `copy_to_user` e `strncpy_from_user`?"
> **Sua Resposta:**  
> *"Por três razões críticas de arquitetura e segurança:*  
> 1. *Espaços de memória distintos: o ponteiro do usuário aponta para a tabela de páginas virtual daquele processo. Se tentarmos ler diretamente sem validação, o ponteiro pode apontar para um endereço inválido (`NULL` ou não mapeado), gerando um Page Fault não tratado que causaria **Kernel Panic** (travando todo o sistema).*  
> 2. *Segurança: um processo malicioso poderia passar um ponteiro que aponta para estruturas internas de dados do kernel. Se o kernel escrevesse nele cegamente, permitiria escalonamento de privilégio ou corrupção de memória.*  
> 3. *As funções `copy_to_user` e `strncpy_from_user` realizam checagem de limites de endereço (`access_ok`) e usam tabelas especiais de 'fixup' do kernel: se ocorrer um Page Fault, o kernel captura o erro graciosamente e retorna `-EFAULT` em vez de travar."*

#### ❓ Pergunta 3: "Quais arquivos do kernel precisaram ser modificados para registrar as novas syscalls?"
> **Sua Resposta:**  
> *"Modificamos quatro pontos principais:*  
> 1. `arch/x86/entry/syscalls/syscall_32.tbl`: onde associamos o número da syscall ao nome da função C no kernel (registramos `386` para `sys_listSleepProcesses` e `387` para `sys_printMessage`).  
> 2. `include/linux/syscalls.h`: onde declaramos os protótipos `asmlinkage long sys_...`.  
> 3. `Makefile` raiz do kernel: incluímos o diretório `syscall/` na variável `core-y` para que o compilador do kernel entre na pasta e monte os objetos.  
> 4. `syscall/`: nosso diretório dedicado contendo os arquivos `.c`, `.h` e o `Makefile` local (`obj-y := processInfo.o sleepProcesses.o printMessage.o`)."*

#### ❓ Pergunta 4: "Como você identificou se um processo estava em sleep no Desafio 1?"
> **Sua Resposta:**  
> *"Usamos a macro do kernel `for_each_process(proces)`, que percorre a lista circular duplamente encadeada de `struct task_struct`. Em cada nó, checamos o campo `proces->state`:*  
> - `TASK_INTERRUPTIBLE`: processo dormindo à espera de um recurso ou evento (por exemplo, aguardando dados da rede ou teclado), mas que pode ser acordado por sinais como `SIGINT` ou `SIGKILL`.  
> - `TASK_UNINTERRUPTIBLE`: processo em sleep profundo aguardando uma operação crítica de hardware (como leitura em disco), que não pode ser interrompida nem por sinais sob risco de corromper o estado do driver."*

---

## 3. Entrega 2: Desafio do Tutorial 2.3 (Device Driver com Parâmetros)

### Como Apresentar (Entrega 2)
> *"Professor, no Desafio do Tutorial 2.3 desenvolvemos um driver de caractere para o algoritmo de criptografia simétrica XTEA, acessível via `/dev/xtea_driver`. O grande desafio foi torná-lo parametrizável: em vez de uma chave estática fixa no código, o driver suporta chaves definidas pelo usuário passadas no momento da carga via `modprobe xtea_driver key0=... key1=... key2=... key3=...`. O driver faz o parse das chaves hexadecimais de 32 bits, inicializa o estado interno e permite que aplicações enviem comandos de escrita para encriptar e leiam os blocos cifrados ou decifrados."*

### Perguntas e Respostas (Tutorial 2.3)

#### ❓ Pergunta 1: "Qual a diferença entre um driver compilado estaticamente no kernel (builtin) e um Kernel Loadable Module (.ko)?"
> **Sua Resposta:**  
> *"Um driver **builtin** é compilado junto com a imagem monolítica do kernel (`bzImage`). Ele sempre consome memória RAM desde o boot e, para qualquer alteração ou atualização, é necessário recompilar todo o kernel e reiniciar a máquina.*  
> *Já um **Módulo Carregável (Loadable Kernel Module - .ko)** é um binário de relocação dinâmica (ELF) que pode ser inserido (`insmod`/`modprobe`) e removido (`rmmod`) em tempo de execução sem reiniciar o sistema. Ele utiliza as macros `module_init()` e `module_exit()`, reduzindo o consumo de memória ao carregar drivers apenas quando o hardware ou serviço for efetivamente utilizado."*

#### ❓ Pergunta 2: "Como funciona a macro `module_param` e em que momento ela é avaliada?"
> **Sua Resposta:**  
> *"A macro `module_param(nome_variavel, tipo, permissoes)` registra uma entrada na seção ELF do módulo que informa ao subsistema de carga do kernel (`sys_init_module`) como preencher essa variável. Quando o comando `modprobe xtea_driver key0='f0e1d2c3'` é executado, o kernel lê a linha de comando, converte os tipos e preenche a variável global em memória **antes** de disparar a função `module_init` (`xtea_init`). Assim, logo na primeira linha da nossa função de inicialização, a chave customizada já está disponível para uso."*

#### ❓ Pergunta 3: "O que é o Major Number e a estrutura `struct file_operations`?"
> **Sua Resposta:**  
> *"O **Major Number** é o identificador que associa o arquivo especial no diretório `/dev` ao driver específico dentro do kernel. Quando o kernel vê um nó com o major cadastrado, ele sabe qual driver deve atender as chamadas.*  
> *A estrutura `file_operations` é uma tabela de ponteiros de função que mapeia as chamadas de sistema da VFS (Virtual File System) para as funções do nosso driver: quando uma aplicação chama `open()`, `read()`, `write()` ou `close()`, a VFS direciona para as nossas funções `dev_open`, `dev_read`, `dev_write` e `dev_release`."*

#### ❓ Pergunta 4: "Como funciona o algoritmo XTEA dentro do driver?"
> **Sua Resposta:**  
> *"O XTEA (Extended Tiny Encryption Algorithm) é uma cifra de bloco baseada em uma rede de Feistel. Ele trabalha com blocos de dados de 64 bits divididos em duas metades de 32 bits (`v[0]` e `v[1]`) e uma chave de 128 bits dividida em quatro partes de 32 bits (`key[0]` a `key[3]`). O algoritmo executa 32 rodadas (64 iterações de Feistel) com operações simples de shift, XOR e soma com uma constante áurea (`delta = 0x9E3779B9`), o que o torna ideal para drivers de kernel por ser extremamente rápido e não exigir alocações pesadas."*

---

## 4. Entrega 3: Escalonador de Disco SSTF (Tutorial 2.4)

### Como Apresentar (Entrega 3)
> *"Professor, na terceira entrega implementamos um escalonador de I/O de disco: o algoritmo SSTF (Shortest Seek Time First) no subsistema de blocos do Kernel Linux. Baseamo-nos no `noop-iosched.c`, introduzindo o rastreamento dinâmico da posição do cabeçote do disco (`head_pos`). Na função de despacho (`sstf_dispatch`), o algoritmo examina todas as requisições pendentes na fila e seleciona aquela com o menor deslocamento físico em relação à posição atual do cabeçote ($|\text{setor} - \text{head\_pos}|$). Para os testes, adicionamos um segundo disco (`sdb.bin`) sem sistema de arquivos no QEMU para demonstrar nos logs do kernel (`dmesg`) que as requisições geradas propositalmente fora de ordem são reordenadas pelo critério de menor busca."*

### Perguntas e Respostas (Tutorial 2.4)

#### ❓ Pergunta 1: "Qual a função do I/O Scheduler no kernel e por que ele é crucial para discos mecânicos (HDDs)?"
> **Sua Resposta:**  
> *"Em dispositivos de armazenamento mecânicos (discos magnéticos), a operação mais lenta é o movimento físico do braço de leitura/escrita entre as trilhas (seek time), que leva vários milissegundos — uma eternidade comparada aos nanossegundos da CPU e da RAM. O papel do I/O Scheduler (Elevador) é interceptar as requisições de I/O vindas do VFS e do Page Cache, realizar mesclagem de blocos contíguos (*merging*) e reordenar as requisições (*sorting*) de modo a minimizar o deslocamento do cabeçote e maximizar o throughput global do disco."*

#### ❓ Pergunta 2: "Como foi implementada a lógica do SSTF no código do kernel?"
> **Sua Resposta:**  
> *"Criamos o arquivo `block/sstf-iosched.c` contendo a estrutura `struct sstf_data`, onde mantemos a fila duplamente encadeada (`struct list_head queue`) e a variável `sector_t head_pos` (iniciada em 0).*  
> *Quando a camada de bloco chama o despacho (`sstf_dispatch`), iteramos por todas as requisições com `list_for_each_entry(rq, &sd->queue, queuelist)`. Para cada requisição, calculamos a distância absoluta:*  
> $$\text{dist} = |\text{blk\_rq\_pos}(rq) - \text{head\_pos}|$$  
> *Identificamos a requisição com o `min_distance`, removemos da nossa fila com `list_del_init`, despachamos com `elv_dispatch_sort` e atualizamos `head_pos = blk_rq_pos(best_rq) + blk_rq_sectors(best_rq)`."*

#### ❓ Pergunta 3: "Qual a diferença de comportamento entre o NOOP e o SSTF?"
> **Sua Resposta:**  
> *"O escalonador **NOOP** é essencialmente uma fila FIFO (First-In, First-Out) que apenas mescla requisições adjacentes, mas atende na estrita ordem em que chegam. Se enviarmos requisições para os setores [1000, 100, 800, 200, 700, 300], o NOOP atenderá exatamente nessa ordem desordenada, fazendo o cabeçote ziguezaguear pelo disco todo.*  
> *O **SSTF**, partindo da posição 0 ou 100, selecionará a requisição mais próxima a cada passo: atenderá 100 -> 200 -> 300 -> 700 -> 800 -> 1000, minimizando drasticamente o deslocamento total do braço mecânico."*

#### ❓ Pergunta 4: "Qual é a principal desvantagem teórica do SSTF e como outros escalonadores como SCAN e LOOK evitam isso?"
> **Sua Resposta:**  
> *"O principal problema do SSTF é a **Inanição (Starvation)**. Se requisições continuarem chegando em setores concentrados próximos à posição atual do cabeçote, requisições em setores distantes podem ficar aguardando indefinidamente na fila.*  
> *Para evitar inanição, o algoritmo **SCAN (Elevador)** move a cabeça continuamente em uma direção até a borda do disco atendendo todos os pedidos no caminho e só então inverte o sentido. O **LOOK** faz o mesmo, mas inverte a direção assim que atende o último pedido daquela direção, sem ir até o final físico do disco. O Linux implementa isso de forma moderna no escalonador **Deadline**, que usa listas ordenadas por setor combinadas com timers FIFO para garantir que nenhuma requisição expire."*

#### ❓ Pergunta 5: "Por que nos testes foi utilizado um disco secundário `/dev/sdb` em vez do disco do sistema `/dev/sda`?"
> **Sua Resposta:**  
> *"Porque o disco principal `/dev/sda` hospeda o sistema de arquivos raiz (`rootfs`). A todo instante o kernel, os daemons (`init`, `syslogd`, `klogd`) e a execução dos próprios comandos de terminal geram acessos ao disco para ler bibliotecas e gravar logs. Esse fluxo concorrente poluiria a fila de I/O, tornando impossível isolar e comprovar de forma determinística que os setores do nosso teste foram despachados pela lógica do SSTF. Com `/dev/sdb` (acesso raw direto), apenas a nossa aplicação de teste gera requisições."*

---

## 5. Dicas Gerais de Postura e Domínio do Código

1. **Fale com segurança dos termos técnicos:** Use com naturalidade expressões como *Ring 0*, *Ring 3*, *VFS*, *Task Struct*, *Elevator*, *Dispatch*, *Kernel Space*, *User Space*.
2. **Mostre onde está o código:** Tenha o VS Code ou terminal aberto nas pastas:
   - `linux-4.13.9/syscall/` e `kernel_syscalls.patch`
   - `buildroot/modules/xtea_driver/xtea_driver.c`
   - `linux-4.13.9/block/sstf-iosched.c`
3. **Se o professor pedir para ver uma alteração específica no kernel:** Mostre o `git diff` ou o patch consolidado:
   ```bash
   git log -n 5 --oneline
   ```
4. **Foco no "porquê":** Professores de Sistemas Operacionais adoram saber *o porquê* das escolhas (por que usou `copy_to_user`, por que SSTF sofre starvation, por que `O_SYNC` no teste de disco). Decorar as respostas deste guia garante 100% de preparo para qualquer arguição!

