# 4. Investigação prática além dos tutoriais

## Questão experimental

Como muda a observação de memória de um processo quando ele toca páginas de uma região anônima versus quando lê/toca um arquivo mapeado?

Esse caso extrapola os tutoriais ao relacionar espaço virtual, memória residente e mapeamentos apoiados por arquivo. Execute a mesma lógica em Linux e Windows; não espere que os nomes dos contadores ou os números sejam iguais.

## Carga de teste e limites

Use um programa pequeno e finito, com os mesmos passos em ambos sistemas:

1. Registre a linha de base antes do processo.
2. Reserve uma região anônima de **16 MiB**.
3. Toque uma posição por página (obtendo o tamanho de página do sistema), e registre o total de bytes tocados.
4. Crie um arquivo temporário de **16 MiB**, mapeie-o e toque uma posição por página; registre separadamente esta fase.
5. Espere um intervalo fixo para fazer a coleta enquanto o processo permanece vivo.
6. Libere/unmap as regiões, feche e remova o arquivo temporário, encerre normalmente e registre a coleta posterior.

Não amplie o limite, não faça alocação em loop ilimitado, não force OOM e não altere swap/pagefile, overcommit ou limites do sistema. Pare se o sistema apresentar pressão inesperada. O arquivo temporário deve ficar numa pasta exclusiva do teste, não em diretórios importantes; remova somente o arquivo criado pelo próprio ensaio.

## Métricas e coletas

Em cada fase, colete no Linux `free`, `vmstat`, `/proc/<PID>/status` e, se existir, `/proc/<PID>/smaps_rollup`. No Windows, registre `Get-Process` para o PID e os valores do Gerenciador de Tarefas/Monitor de Desempenho para processo e sistema. Se puder consultar os mapeamentos no Windows, use `VirtualQuery` no próprio programa para classificar as regiões.

Mantenha as três fases separadas:

| Fase | Esperado observar | Não concluir sem evidência |
|---|---|---|
| Antes | linha de base e ruído de processos em fundo | que memória disponível é sempre RAM “ociosa” |
| Anônima tocada | mudança em métricas virtuais/privadas e residentes | que a reserva inteira tornou-se residente só por ter sido aceita |
| Arquivo mapeado tocado | mapeamento e atividade relacionada a arquivo/cache | que toda página do arquivo pertence exclusivamente ao processo |
| Após liberar | queda de parte da memória atribuída ao processo | que cache do sistema precisa desaparecer imediatamente |

Faça **três rodadas por sistema e por caso**. Registre resultado bruto e unidade, duração da coleta, arquitetura e tamanho de página. O tamanho fixo evita teste de estresse; não constitui benchmark de desempenho.

## Análise

1. Explique o que ocorreu com VIRT/WorkingSet/PrivateMemory, commit, paginação e memória disponível, usando definições oficiais dos contadores.
2. Separe observação direta (saída) de interpretação (mecanismo provável).
3. Discuta diferenças entre paginação de arquivo, swap/pagefile, memória residente e memória comprometida.
4. Relate limitações de execução em Windows host versus Linux VM. Só compare tempo/latência se condições de hardware, workload e medição forem realmente controladas.
5. Relacione os resultados a pelo menos uma fonte técnica primária por sistema e a conceitos da disciplina.

O roteiro não afirma resultados para esse experimento; eles só podem ser adicionados depois de executar e guardar as saídas reais.
