# Atividade 3 — `vmstat`

## Objetivo

Observar estatísticas de memória e de atividade do sistema, distinguindo contadores acumulados de medições ao longo de um intervalo.

## Procedimento

```sh
vmstat -s
vmstat 1 5
```

O primeiro comando fornece totais/contadores acumulados. O segundo coleta cinco amostras com intervalo de um segundo. Em várias implementações, a primeira linha do modo intervalado resume o período desde o boot; use as linhas seguintes para comparar intervalos equivalentes. Verifique `vmstat --help` ou `man vmstat` para a implementação disponível.

## Como interpretar

- Na saída `-s`, compare os totais de memória e swap com `/proc/meminfo`; contadores de CPU, interrupções e forks não são medidas instantâneas.
- No modo intervalado, `si`/`so` indicam atividade de swap no intervalo. Valores persistentemente diferentes de zero sob carga podem sugerir pressão, mas não provam, sozinhos, degradação.
- `r`, `b`, `free`, `buff` e `cache` têm significados que variam com a implementação e a unidade; consulte o manual correspondente.
- Paginação de/para armazenamento e troca de páginas para swap são fenômenos relacionados, mas não idênticos.
- Amostras curtas e uma carga não controlada podem ser ruidosas. Compare séries com a mesma duração, carga e configuração.

## Evidência a registrar

Salve tanto `vmstat -s` quanto a série intervalada. Anote a duração, o número de amostras, a carga iniciada para o teste e se a primeira amostra foi excluída da comparação. Se `vmstat` não estiver instalado na imagem Buildroot, não conclua que os contadores não existem: documente a ferramenta ausente e use `/proc` como observação complementar.
