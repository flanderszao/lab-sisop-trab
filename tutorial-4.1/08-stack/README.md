# Atividade 8 — limite de pilha

## Objetivo

Distinguir limite de pilha de heap, interpretar `RLIMIT_STACK` e observar o efeito de um limite controlado sobre um processo.

## Procedimento

Leia os limites da sessão:

```sh
ulimit -Ss
ulimit -Hs
```

O Bash normalmente exibe esses limites em KiB. As funções `getrlimit()`/`setrlimit()` usam `struct rlimit`; os valores e limites efetivos variam por sistema e ambiente. Se compilar o exemplo `getstklim.c` do tutorial, registre o compilador e trate `RLIM_INFINITY` conforme a API, em vez de presumir que o valor especial seja bytes comuns.

O limite de teste deve ser aplicado a um processo-filho isolado, por exemplo através de uma subshell dedicada. Não reduza o limite do shell de trabalho nem teste com programas essenciais. Restaure a sessão encerrando a subshell e abrindo uma nova.

## Como interpretar

- A pilha armazena quadros de chamada e dados automáticos; o heap é uma região distinta usada por alocadores como `malloc`.
- `RLIMIT_STACK` impõe um limite ao processo. Uma recursão profunda ou grandes variáveis automáticas podem esgotar a pilha, mas o sintoma não é necessariamente igual em todas as arquiteturas/compiladores.
- Uma falha de segmentação decorrente de violar acesso/limite de pilha não é o mesmo evento que a seleção de uma vítima pelo OOM killer.
- O limite soft corrente não pode exceder o hard; aumentar o limite hard pode exigir privilégios.
- O exemplo do tutorial em que `ls` falha não é uma saída garantida: dependências, shell, arquitetura e build influenciam o consumo de pilha.

## Evidência

Registre `ulimit -Ss`, `ulimit -Hs`, arquitetura, comando de teste e saída/estado do processo. Não classifique uma falha como OOM sem evidência do kernel.
