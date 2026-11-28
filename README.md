# Projeto-ITP-C-digo-de-barras-EAN-8
# Projeto ITP – Código de barras EAN-8

## Arquivos
- `gerar_ean8.c`     → main() do programa que gera a imagem PBM
- `extrair_ean8.c`   → main() do programa que extrai o identificador
- `compartilhado.h`  → código usado pelos dois programas: struct Imagem (alocação dinâmica),
                       funções de ler/salvar PBM e funções do padrão EAN-8
- `Makefile`         → compila cada programa separadamente

## Compilar (cada programa separadamente)
    gcc -Wall -o gerar_ean8 gerar_ean8.c
    gcc -Wall -o extrair_ean8 extrair_ean8.c
(ou simplesmente `make`)

## Usar
    ./gerar_ean8 40170725                          (padrão: margem 4, 3 pixels por área, altura 50, arquivo ean8.pbm)
    ./gerar_ean8 40170725 10 4 80 codigo.pbm       (identificador, margem, pixels por área, altura, nome do arquivo)
    ./extrair_ean8 codigo.pbm                      (imprime 40170725)
