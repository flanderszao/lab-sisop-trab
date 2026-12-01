# 1. Metodologia e condições de comparação

## Pergunta de investigação

Como Linux e Windows expõem a memória de um processo e a memória disponível do sistema, e como diferem as regiões, permissões e métricas observáveis quando um processo reserva e toca memória anônima ou mapeada em arquivo?

## Sistemas a comparar

- **Linux de referência disponível:** Buildroot Linux 4.13.9 i686 em QEMU, configurado com 512 MiB e sem swap.
- **Sistema adicional:** Windows nativo na máquina do usuário. Registrar edição, versão/build e arquitetura.

Esta comparação é válida como estudo exploratório, mas os ambientes atuais não são perfeitamente equivalentes: o QEMU observado é uma VM i686 com RAM fixa; o Windows é um host possivelmente x64, com hardware, processos de fundo, memória e pagefile próprios. Não atribua diferenças diretamente ao sistema operacional sem discutir esses fatores.

### Como melhorar o controle experimental

1. Use o mesmo computador físico para ambos os ensaios, quando possível.
2. Registre RAM física, RAM virtual atribuída, pagefile/swap, número de CPUs, arquitetura do processo e hypervisor.
3. Para uma comparação mais controlada, rode um Linux convidado no mesmo computador Windows, com RAM virtual fixa (por exemplo, 512 MiB, se a máquina comportar), e compare o convidado com o Windows host. Identifique claramente que um é convidado e outro host.
4. Se usar as execuções previamente registradas em Codespaces, não alegue que elas ocorreram no mesmo hardware do Windows. Compare mecanismos e formas de observação, não latências ou quantidades absolutas como se fossem diretamente equivalentes.
5. Não desative ASLR, pagefile ou proteção do sistema para “igualar” os resultados. Registre as configurações existentes.

## Controles para cada rodada

Registre antes de cada rodada:

- data/hora e identificador da execução;
- OS, versão/build, arquitetura, kernel e distribuição;
- hardware/VM, RAM total/atribuída, swap/pagefile e CPUs;
- compilador, versão, flags, arquitetura e formato do executável;
- processo testado, comando, PID e duração;
- carga inicial e aplicações relevantes em execução;
- ferramenta e definição de cada contador.

Faça três rodadas do experimento adicional por caso. Use o mesmo limite de bytes e a mesma regra de tocar páginas. Se reiniciar uma VM entre rodadas não for possível, registre a ordem e não apresente a variação como uma amostra independente.

## Regras de interpretação

- Compare **tendências, categorias e definições**, não endereços virtuais absolutos.
- Windows `WorkingSet`, `PrivateMemorySize`, memória comprometida e Linux RSS/VIRT/`Committed_AS` são medidas diferentes; explique cada uma antes de relacioná-las.
- RAM “livre” pode ser usada como cache e não é, isoladamente, a melhor medida de pressão. Use também memória disponível, compromisso, paginação e contexto.
- Distingua reserva de espaço virtual, memória comprometida e páginas residentes/tocadas.
- Distingua BSS de heap; heap não é sinônimo de toda memória dinâmica, pois alocadores podem usar mapeamentos.
- Não infira política de gerenciamento apenas a partir de uma captura instantânea.
- Não conclua “mais eficiente” sem uma métrica definida, ensaios repetidos e discussão de ruído/limitações.

## Segurança e contenção

O experimento comparativo deste roteiro tem limite baixo e fixo, e não procura esgotar RAM. Não execute no host os programas ilimitados de OOM do Tutorial 4.1. Não altere globalmente políticas Linux de overcommit ou configuração de memória do Windows. Para a comparação proposta não é necessário usar administrador.
