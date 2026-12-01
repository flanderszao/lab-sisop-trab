# 6. Modelo de coleta e análise

Copie as tabelas para o relatório final ou preencha neste arquivo. Não transforme “a coletar” em valores estimados.

## 6.1 Identificação do ambiente

| Campo | Linux Buildroot/QEMU | Windows local |
|---|---|---|
| OS/edição e versão | Linux 4.13.9 | a coletar |
| Arquitetura do SO/processo | i686 / i686 | a coletar |
| Hardware/hypervisor | QEMU 6.2.0 | a coletar |
| RAM total/atribuída | 512 MiB | a coletar |
| Swap/pagefile | sem swap | a coletar |
| Compilador e versão | a completar por ensaio | a coletar |
| Flags/formato executável | tutorial 4.2: sem PIE, ET_EXEC | a coletar |
| Ferramentas de medição | procps-ng, `/proc`, módulo 4.13.9 | a coletar |
| Data/hora e ID de execução | a coletar por nova rodada | a coletar |

## 6.2 Tutorial 4.1 — estado do sistema

| Métrica | Linux — valor/unidade/fonte | Windows — valor/unidade/fonte | Observação sobre definição |
|---|---|---|---|
| Memória total | baseline: 511376 kB | a coletar | |
| Memória disponível | baseline: 496684 kB | a coletar | |
| Memória livre | baseline: 502004 kB | a coletar | não usar isoladamente |
| Swap/pagefile | baseline Linux: 0 kB | a coletar | |
| Commit/overcommit | baseline Linux: modo 0, razão 50, limit 255688 kB, committed 2004 kB | a coletar | políticas diferentes |
| Paginação | a coletar em série temporal | a coletar em série temporal | ferramenta/contador e intervalo |
| Buddy/slab ou observação interna | `/proc/buddyinfo`, `/proc/slabinfo` disponíveis | sem equivalente direto usado | |
| Limite de pilha | Linux soft 8192 KiB na coleta inicial | a coletar/documentar | limites não idênticos |

## 6.3 Tutorial 4.2 — regiões do processo

| Sistema/execução | PID | CODE | DATA | BSS | STACK local | Região/permissão para cada endereço |
|---|---:|---:|---:|---:|---:|---|
| Linux QEMU registrado | 97 | `0x80491ac` | `0x804c008` | `0x804c034` | `0xbf9c71fc` | conferir relatório 4.2 |
| Windows local | a coletar | a coletar | a coletar | a coletar | a coletar | base, tamanho, state, protect, type |

Anexe linhas relevantes de `/proc/<PID>/maps` no Linux e os resultados de `VirtualQuery` no Windows. Identifique as regiões de DLL/bibliotecas, heap, stack e mapeamentos, mas não alegue equivalência exata entre suas estruturas.

## 6.4 Investigação adicional: anônimo versus arquivo mapeado

Cada célula deve incluir o valor, unidade, nome do contador e horário relativo à fase. Repetir três vezes para cada caso em cada sistema.

| Sistema | Caso | Repetição | Antes | Depois de tocar páginas | Após liberar | Resultado/observações |
|---|---|---:|---|---|---|---|
| Linux | anônimo 16 MiB | 1 | a coletar | a coletar | a coletar | |
| Linux | arquivo 16 MiB | 1 | a coletar | a coletar | a coletar | |
| Windows | anônimo 16 MiB | 1 | a coletar | a coletar | a coletar | |
| Windows | arquivo 16 MiB | 1 | a coletar | a coletar | a coletar | |

Adicione linhas para repetições 2 e 3. Não misture working set, RSS, memória comprometida e disponibilidade numa coluna sem preservar a definição.

## 6.5 Registro de fontes

| Afirmação sustentada | Fonte/entidade | Versão/data | URL ou referência | Data de acesso | Primária? |
|---|---|---|---|---|---|
| Métrica Linux (`/proc`, `vmstat`, overcommit) | documentação Linux/man-page correspondente | a preencher | a preencher | a preencher | |
| `VirtualQuery` e tipos de região | Microsoft Learn / Windows SDK | a preencher | a preencher | a preencher | |
| Métricas de processo/PerfMon | documentação Microsoft da API/contador usado | a preencher | a preencher | a preencher | |
| Contexto de memória virtual | livro/artigo acadêmico | a preencher | a preencher | a preencher | |

Prefira documentação oficial das versões efetivamente testadas. Use fontes acadêmicas para contextualizar, não para substituir as medições.

## 6.6 Estrutura de análise crítica

Para cada resultado, escreva em sequência:

1. **Observação:** o que a saída mostrou, com valor/unidade/fonte.
2. **Interpretação:** qual mecanismo pode explicar o resultado.
3. **Comparação:** o que é semelhante e diferente, respeitando a definição de cada contador.
4. **Contexto:** versão, arquitetura, configuração, pagefile/swap, loader/ASLR e condições de execução.
5. **Limitação:** o que o experimento não permite concluir.
6. **Fonte:** documentação que confirma a semântica alegada.

## 6.7 Checklist antes de fechar o artigo

- [ ] Os dois tutoriais foram relacionados à pergunta de pesquisa.
- [ ] Há pelo menos um segundo sistema operacional com dados próprios, não apenas descrição bibliográfica.
- [ ] A investigação prática adicional está concluída, limitada e reproduzível.
- [ ] As condições e diferenças host/VM estão declaradas.
- [ ] As saídas brutas e comandos foram preservados.
- [ ] Métricas com definições diferentes não foram tratadas como equivalentes.
- [ ] Resultados de exemplo dos tutoriais não foram apresentados como medições.
- [ ] A análise discute evidências, decisões de projeto e limites, não apenas lista ferramentas.
- [ ] Cada afirmação técnica importante tem fonte pertinente e identificável.
