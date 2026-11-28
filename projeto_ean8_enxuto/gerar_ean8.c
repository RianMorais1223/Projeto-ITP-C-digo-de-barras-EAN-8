/* gerar_ean8.c - gera uma imagem PBM com o código de barras EAN-8

   Uso: ./gerar_ean8 IDENTIFICADOR [margem] [pixels_por_area] [altura] [arquivo]
   Exemplo: ./gerar_ean8 40170725 4 3 50 codigo.pbm

   Compilar: gcc -o gerar_ean8 gerar_ean8.c */

#include <stdio.h>
#include <stdlib.h>
#include "compartilhado.h"

int main(int argc, char *argv[]) {
    /* Valores padrão (usados se o usuário não informar os opcionais) */
    int margem = 4;
    int pixels_por_area = 3;
    int altura = 50;
    char *nome_arquivo = "ean8.pbm";

    /* O identificador é obrigatório */
    if (argc < 2 || argc > 6) {
        printf("Uso: %s IDENTIFICADOR [margem] [pixels_por_area] [altura] [arquivo]\n", argv[0]);
        return 1;
    }
    char *id = argv[1];

    /* 1. Valida o identificador */
    int erro = validar_identificador(id);
    if (erro == 1) {
        printf("Erro: o identificador contém valores não numéricos.\n");
        return 1;
    }
    if (erro == 2) {
        printf("Erro: o identificador não possui 8 dígitos.\n");
        return 1;
    }
    if (erro == 3) {
        printf("Erro: o dígito verificador do identificador é inválido.\n");
        return 1;
    }

    /* 2. Lê os argumentos opcionais, se foram informados */
    if (argc >= 3) {
        margem = atoi(argv[2]);
    }
    if (argc >= 4) {
        pixels_por_area = atoi(argv[3]);
    }
    if (argc >= 5) {
        altura = atoi(argv[4]);
    }
    if (argc >= 6) {
        nome_arquivo = argv[5];
    }

    if (margem < 0 || pixels_por_area < 1 || altura < 1) {
        printf("Erro: margem, pixels por área e altura precisam ser números válidos.\n");
        return 1;
    }

    /* 3. Se o arquivo já existe, pergunta se pode sobrescrever */
    FILE *teste = fopen(nome_arquivo, "r");
    if (teste != NULL) {
        fclose(teste);

        char resposta[20] = "n";
        printf("O arquivo %s já existe. Deseja sobrescrevê-lo? (s/n): ", nome_arquivo);
        scanf("%19s", resposta);

        if (resposta[0] != 's' && resposta[0] != 'S') {
            printf("Erro: arquivo resultante já existe\n");
            return 1;
        }
    }

    /* 4. Transforma o identificador nas 67 áreas de '0' e '1' */
    char areas[TOTAL_AREAS + 1];
    codificar_ean8(id, areas);

    /* 5. Cria a imagem (toda branca) */
    int largura_imagem = TOTAL_AREAS * pixels_por_area + 2 * margem;
    int altura_imagem = altura + 2 * margem;

    Imagem *img = criar_imagem(largura_imagem, altura_imagem);
    if (img == NULL) {
        printf("Erro: não foi possível criar a imagem (memória insuficiente).\n");
        return 1;
    }

    /* 6. Pinta as barras: para cada linha do código e para cada área '1',
          pinta "pixels_por_area" pixels de preto */
    for (int y = margem; y < margem + altura; y++) {
        for (int i = 0; i < TOTAL_AREAS; i++) {
            if (areas[i] == '1') {
                for (int k = 0; k < pixels_por_area; k++) {
                    int x = margem + i * pixels_por_area + k;
                    escrever_pixel(img, x, y, 1);
                }
            }
        }
    }

    /* 7. Salva o arquivo PBM e libera a memória */
    if (salvar_pbm(img, nome_arquivo) == 0) {
        printf("Erro: não foi possível gravar o arquivo %s.\n", nome_arquivo);
        liberar_imagem(img);
        return 1;
    }

    liberar_imagem(img);
    printf("Imagem %s gerada com sucesso.\n", nome_arquivo);
    return 0;
}
