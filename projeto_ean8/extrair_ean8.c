/* extrair_ean8.c - extrai o identificador de um código EAN-8 em uma imagem PBM

   Uso: ./extrair_ean8 arquivo.pbm

   Compilar: gcc -o extrair_ean8 extrair_ean8.c */

#include <stdio.h>
#include "compartilhado.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: %s arquivo.pbm\n", argv[0]);
        return 1;
    }

    /* 1. Lê a imagem. Se o arquivo não existe ou não é PBM válido, avisa */
    Imagem *img = ler_pbm(argv[1]);
    if (img == NULL) {
        printf("Erro: o arquivo é inválido.\n");
        return 1;
    }

    /* 2. Procura o primeiro pixel preto da imagem (de cima para baixo, da
          esquerda para a direita). Ele é o início do código de barras. */
    int linha = -1;
    int coluna = -1;

    for (int y = 0; y < img->altura && linha == -1; y++) {
        for (int x = 0; x < img->largura && linha == -1; x++) {
            if (ler_pixel(img, x, y) == 1) {
                linha = y;
                coluna = x;
            }
        }
    }

    if (linha == -1) {
        printf("Erro: código de barras não encontrado.\n");
        liberar_imagem(img);
        return 1;
    }

    /* 3. Calcula a largura de uma área: o marcador inicial começa com uma
          barra de uma área só, então basta contar os pixels pretos seguidos */
    int largura_area = 0;
    while (coluna + largura_area < img->largura &&
           ler_pixel(img, coluna + largura_area, linha) == 1) {
        largura_area++;
    }

    /* O código inteiro precisa caber na imagem */
    if (coluna + TOTAL_AREAS * largura_area > img->largura) {
        printf("Erro: código de barras não encontrado.\n");
        liberar_imagem(img);
        return 1;
    }

    /* 4. Lê os pixels de cada uma das 67 áreas e monta a sequência de 0s e 1s */
    char areas[TOTAL_AREAS + 1];
    for (int i = 0; i < TOTAL_AREAS; i++) {
        int x = coluna + i * largura_area;
        if (ler_pixel(img, x, linha) == 1) {
            areas[i] = '1';
        } else {
            areas[i] = '0';
        }
    }
    areas[TOTAL_AREAS] = '\0';

    liberar_imagem(img);   /* a imagem não é mais necessária */

    /* 5. Transforma as áreas em dígitos */
    char id[9];
    if (decodificar_ean8(areas, id) == 0) {
        printf("Erro: código de barras não encontrado.\n");
        return 1;
    }

    /* 6. Confere o dígito verificador */
    if (id[7] - '0' != calcular_digito_verificador(id)) {
        printf("Erro: dígito verificador inválido (leitura incorreta, tente novamente).\n");
        return 1;
    }

    printf("%s\n", id);
    return 0;
}
