# Etapa 4 — mapa de memória em `/proc`

## Objetivo

Usar a interface padrão do Linux para confirmar em que VMA caem os endereços impressos pelo programa C e reportados pelo módulo.

## Procedimento

Enquanto `seg` ainda estiver em execução:

```sh
cat /proc/<PID>/maps
```

Troque `<PID>` pelo PID impresso pelo programa. Para localizar apenas intervalos/nomes mais úteis:

```sh
grep -E 'seg|\[heap\]|\[stack\]|vdso|vvar' /proc/<PID>/maps
```

Cada linha traz intervalo virtual, permissões, offset, dispositivo, inode e, se existir, caminho do arquivo mapeado. As letras de permissão mais comuns são `r` leitura, `w` escrita, `x` execução e `p` privado/COW ou `s` compartilhado.

## Correlacionar os endereços

Para cada endereço impresso por `seg`, encontre a linha em que `início <= endereço < fim`:

- `CODE` deve cair em mapeamento executável do binário.
- `DATA` e `BSS` devem cair em região gravável do binário; podem estar na mesma VMA, e a BSS pode estender a região de dados.
- `STACK` deve cair na VMA `[stack]` do processo principal.

`[heap]` é normalmente a região associada a `brk`; não é o nome alternativo da BSS. O mapa pode conter várias regiões com o mesmo arquivo, bibliotecas e mapeamentos anônimos.

## Limites

`/proc/<pid>/maps` é uma fotografia e depende das permissões de acesso, namespaces e vida útil do processo. O layout muda entre execuções quando ASLR está ativo. A informação de `maps` descreve endereços e permissões, não informa por si só quantas páginas estão residentes em RAM; para isso consulte interfaces como `smaps`/`smaps_rollup`.
