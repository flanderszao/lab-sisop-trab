# Atividade 5 — páginas e alocadores do kernel

## Objetivo

Relacionar as interfaces observáveis do kernel com os conceitos de páginas, alocação buddy e caches de objetos descritos nas seções 6.1–6.6. A inspeção abaixo é somente leitura; não se deve chamar rotinas internas do kernel em um programa de usuário.

## Procedimento de observação

```sh
getconf PAGESIZE
cat /proc/buddyinfo
cat /proc/slabinfo
slabtop -o
```

`slabtop` pode não existir na imagem mínima. Registre a ausência em vez de alterar a configuração do sistema em meio à coleta.

## Como interpretar

- O tamanho de página vem da arquitetura/configuração; não presuma que seja sempre 4096 bytes.
- `/proc/buddyinfo` informa blocos livres por nó NUMA, zona e ordem. Uma contagem baixa em ordens altas pode indicar falta de blocos fisicamente contíguos grandes mesmo que haja memória livre em ordens menores; isso não é, por si só, prova de falha de alocação.
- `/proc/slabinfo` e `slabtop` mostram caches de objetos do kernel. Cache de slab não é equivalente à memória residente de um processo e parte pode ser recuperável.
- O buddy allocator fornece blocos de páginas em ordens; `kmalloc` atende alocações de kernel que exigem contiguidade física conforme as restrições da chamada; `vmalloc` cria uma região virtualmente contígua sem exigir contiguidade física.
- `__get_free_page(s)` e `kmem_cache_alloc()` são interfaces internas do kernel, não comandos para executar no shell.
- Slab/slub caches reutilizam objetos de tamanho/tipo apropriados. O alocador e detalhes concretos dependem da versão/configuração do kernel.

## Análise e fontes

Anote versão do kernel, arquitetura e zonas exibidas. Para conectar os contadores à implementação, consulte a documentação e o código-fonte da mesma versão (por exemplo, `mm/page_alloc.c` e a implementação de slab/slub). O tutorial menciona nomes de funções e arquivos que podem mudar entre versões; trate-os como pistas para leitura, não como ABI estável.
