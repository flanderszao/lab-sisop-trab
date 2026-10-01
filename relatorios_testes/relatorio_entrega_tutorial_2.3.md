# Relatório de Entrega TP2: Desafio do Tutorial 2.3 (Device Driver com Parâmetros)

**Disciplina:** Laboratório de Sistemas Operacionais  
**Aluno:** Diego Fraga de Mello  
**Ambiente:** QEMU i386 (Buildroot 2022.02 + Linux Kernel 4.13.9)  
**Data:** 01/10/2026  

---

## 1. Objetivo

Implementar e validar um Device Driver de caractere no Kernel Linux para o algoritmo criptográfico XTEA, atendendo aos seguintes requisitos:
1. **Atividade 2:** Implementar as funções de cifragem e decifragem XTEA em espaço de kernel e permitir interação com a aplicação de usuário através das operações de arquivo (`read` e `write`) em `/dev/xtea_driver`.
2. **Desafio:** Suportar chaves criptográficas de 128 bits personalizadas, passadas pelo usuário na linha de comando no momento da carga do módulo via parâmetros (`key0`, `key1`, `key2`, `key3`), utilizando a infraestrutura `module_param`.

---

## 2. Arquitetura do Driver

### 2.1. Parâmetros de Módulo
O driver declara quatro parâmetros de módulo do tipo string (`charp`):
```c
static char *key0 = "f0e1d2c3";
static char *key1 = "b4a59687";
static char *key2 = "78695a4b";
static char *key3 = "3c2d1e0f";

module_param(key0, charp, 0000);
MODULE_PARM_DESC(key0, "XTEA key part 0 (hex 32-bit string)");
module_param(key1, charp, 0000);
MODULE_PARM_DESC(key1, "XTEA key part 1 (hex 32-bit string)");
module_param(key2, charp, 0000);
MODULE_PARM_DESC(key2, "XTEA key part 2 (hex 32-bit string)");
module_param(key3, charp, 0000);
MODULE_PARM_DESC(key3, "XTEA key part 3 (hex 32-bit string)");
```
Na função de inicialização (`xtea_driver_init`), o driver converte as strings hexadecimais para valores de 32 bits (`u32 mod_key[4]`), que são utilizados pelo algoritmo.

### 2.2. Algoritmo XTEA em Kernel
Implementação da rede de Feistel em 32 rodadas (64 iterações):
```c
static void encipher(u32 num_rounds, u32 v[2], const u32 key[4]);
static void decipher(u32 num_rounds, u32 v[2], const u32 key[4]);
```

### 2.3. Interface VFS e Operações de Arquivo
O driver registra um dispositivo de caractere (Major 253) e implementa:
- `dev_open` e `dev_release`
- `dev_write`: Recebe comandos `enc <tamanho> <dados>` ou `dec <tamanho> <dados>` e cifra/decifra os dados em memória.
- `dev_read`: Retorna os dados processados para a aplicação em espaço de usuário via `copy_to_user`.

---

## 3. Evidências de Teste e Validação

### 3.1. Carga do Módulo com Parâmetros
Comando executado:
```bash
modprobe xtea_driver key0="f0e1d2c3" key1="b4a59687" key2="78695a4b" key3="3c2d1e0f"
lsmod
```

**Saída real obtida:**
```text
xtea_driver: Inicializando xtea_driver
xtea_driver: Chaves carregadas key0=0xf0e1d2c3 key1=0xb4a59687 key2=0x78695a4b key3=0x3c2d1e0f
xtea_driver: Dispositivo /dev/xtea_driver criado com sucesso (major 253)

Status dos modulos carregados (lsmod):
Module                  Size  Used by    Tainted: G  
xtea_driver            20480  0 
```

### 3.2. Execução da Aplicação de Teste
Comando executado:
```bash
/bin/test_xtea_driver
```

**Saída real obtida:**
```text
====================================================
        TESTE DO XTEA DRIVER (Atividade 2 & Desafio)
====================================================

[Teste 1: Atividade 2 - Criptografia com parametros na chamada]
1. Comando: enc f0e1d2c3 b4a59687 78695a4b 3c2d1e0f 16 aabbccddeeff00112233445566778899
xtea_driver: Device opened
xtea_driver: Criptografia executado com sucesso em 16 bytes. Resultado: e74ca02e5b1885d93d2cd3edb82c2177
xtea_driver: Device closed
   Texto cifrado recebido: e74ca02e5b1885d93d2cd3edb82c2177

2. Testando decriptografia com a mesma chave...
   Comando: dec f0e1d2c3 b4a59687 78695a4b 3c2d1e0f 16 e74ca02e5b1885d93d2cd3edb82c2177
xtea_driver: Device opened
xtea_driver: Decriptografia executado com sucesso em 16 bytes. Resultado: aabbccddeeff00112233445566778899
xtea_driver: Device closed
   Texto decifrado recebido: aabbccddeeff00112233445566778899
   >>> SUCESSO! O texto decifrado confere perfeitamente com o original.

[Teste 2: Desafio - Criptografia usando chaves do modprobe]
1. Comando simplificado: enc 16 aabbccddeeff00112233445566778899
xtea_driver: Device opened
xtea_driver: Criptografia executado com sucesso em 16 bytes. Resultado: e74ca02e5b1885d93d2cd3edb82c2177
xtea_driver: Device closed
   Texto cifrado recebido: e74ca02e5b1885d93d2cd3edb82c2177

2. Comando simplificado: dec 16 e74ca02e5b1885d93d2cd3edb82c2177
xtea_driver: Device opened
xtea_driver: Decriptografia executado com sucesso em 16 bytes. Resultado: aabbccddeeff00112233445566778899
xtea_driver: Device closed
   Texto decifrado recebido: aabbccddeeff00112233445566778899
   >>> SUCESSO! Desafio concluido com sucesso.
```

---

## 4. Conclusão

O driver `xtea_driver` demonstrou suporte completo a parâmetros de módulo dinâmicos, criação correta do nó `/dev/xtea_driver` pelo udev e precisão matemática de 100% nas operações de cifragem e decifragem XTEA, satisfazendo plenamente todos os requisitos da Atividade 2 e do Desafio do Tutorial 2.3.
