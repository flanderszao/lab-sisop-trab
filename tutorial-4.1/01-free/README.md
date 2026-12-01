# Atividade 1 — `free`

## Objetivo

Observar a memória física e a área de swap e distinguir memória realmente disponível de memória apenas não ocupada neste instante.

## Procedimento

Na VM Linux, execute:

```sh
free -h
free -w
```

Se a versão instalada não aceitar `-h` ou `-w`, use `free -m`. Em imagens Buildroot, confira `free --help`: o applet do BusyBox pode oferecer opções diferentes do `free` do pacote procps-ng.

Registre a saída, a unidade, a data/hora, a versão do kernel e o tamanho de RAM/swap configurado para a VM.

## Como interpretar

- `total`: RAM reconhecida pelo kernel.
- `used`: memória contabilizada como usada pela implementação da ferramenta; não interprete isoladamente como pressão de memória.
- `free`: páginas atualmente livres.
- `shared`: memória compartilhada (em geral, tmpfs/shmem).
- `buff/cache`: buffers e cache recuperáveis, sujeitos ao uso do sistema.
- `available`: estimativa do que pode ser disponibilizado a aplicações sem começar a usar swap; é mais informativa do que `free`, mas não é uma garantia de alocação.
- A linha `Swap` descreve a área de swap configurada e seu uso, não RAM.

`free` resume dados do kernel, em particular de `/proc/meminfo`; diferenças entre versões podem mudar nomes, arredondamento e fórmulas.

## Registro

| Medida | Valor | Unidade/observação |
|---|---:|---|
| RAM total | a coletar | |
| RAM livre | a coletar | |
| RAM disponível | a coletar | |
| Buffers/cache | a coletar | |
| Swap total/livre/usada | a coletar | |

Não copie os números de exemplo do tutorial como se fossem resultados da sua VM.
