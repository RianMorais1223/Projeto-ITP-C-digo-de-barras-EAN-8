/* compartilhado.h - código usado pelos DOIS programas (gerar_ean8 e extrair_ean8)

   Contém:
     1. a struct Imagem e as funções para manipular imagens e arquivos PBM
     2. as funções do padrão EAN-8 (dígito verificador, validação, codificação
        e decodificação)

   Cada programa inclui este arquivo uma única vez com #include "compartilhado.h". */

#ifndef COMPARTILHADO_H
#define COMPARTILHADO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_AREAS 67   /* 3 + 28 + 5 + 28 + 3 */


/* ================================================================== */
/*  PARTE 1: IMAGEM E ARQUIVOS PBM                                    */
/* ================================================================== */

/* Imagem preto e branco. Cada pixel vale 1 (preto) ou 0 (branco).
   Os pixels ficam em um vetor alocado dinamicamente, linha após linha:
   o pixel da coluna x e linha y está na posição y * largura + x. */
typedef struct {
    int largura;
    int altura;
    int *pixels;
} Imagem;

/* Cria uma imagem toda branca. Retorna NULL se faltar memória. */
Imagem *criar_imagem(int largura, int altura) {
    Imagem *img = malloc(sizeof(Imagem));
    if (img == NULL) {
        return NULL;
    }

    img->largura = largura;
    img->altura = altura;
    img->pixels = malloc(largura * altura * sizeof(int));
    if (img->pixels == NULL) {
        free(img);
        return NULL;
    }

    /* Começa tudo branco */
    for (int i = 0; i < largura * altura; i++) {
        img->pixels[i] = 0;
    }

    return img;
}

/* Libera a memória da imagem */
void liberar_imagem(Imagem *img) {
    free(img->pixels);
    free(img);
}

/* Lê o valor do pixel da coluna x e linha y */
int ler_pixel(Imagem *img, int x, int y) {
    return img->pixels[y * img->largura + x];
}

/* Define o valor (0 ou 1) do pixel da coluna x e linha y */
void escrever_pixel(Imagem *img, int x, int y, int valor) {
    img->pixels[y * img->largura + x] = valor;
}

/* Grava a imagem em um arquivo PBM (P1). Retorna 1 se deu certo e 0 se não. */
int salvar_pbm(Imagem *img, char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "w");
    if (arquivo == NULL) {
        return 0;
    }

    fprintf(arquivo, "P1\n");
    fprintf(arquivo, "%d %d\n", img->largura, img->altura);

    for (int y = 0; y < img->altura; y++) {
        for (int x = 0; x < img->largura; x++) {
            fprintf(arquivo, "%d", ler_pixel(img, x, y));
        }
        fprintf(arquivo, "\n");
    }

    fclose(arquivo);
    return 1;
}

/* Lê um arquivo PBM (P1). Retorna NULL se o arquivo não existe ou é inválido. */
Imagem *ler_pbm(char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        return NULL;
    }

    /* Cabeçalho: "P1" e depois largura e altura */
    char tipo[3];
    int largura, altura;

    if (fscanf(arquivo, "%2s", tipo) != 1 || strcmp(tipo, "P1") != 0) {
        fclose(arquivo);
        return NULL;
    }
    if (fscanf(arquivo, "%d %d", &largura, &altura) != 2 || largura <= 0 || altura <= 0) {
        fclose(arquivo);
        return NULL;
    }

    Imagem *img = criar_imagem(largura, altura);
    if (img == NULL) {
        fclose(arquivo);
        return NULL;
    }

    /* Pixels: o espaço antes do %c ignora espaços e quebras de linha,
       então funciona com ou sem separação entre os 0s e 1s */
    for (int i = 0; i < largura * altura; i++) {
        char c;
        if (fscanf(arquivo, " %c", &c) != 1 || (c != '0' && c != '1')) {
            liberar_imagem(img);
            fclose(arquivo);
            return NULL;
        }
        img->pixels[i] = c - '0';
    }

    fclose(arquivo);
    return img;
}


/* ================================================================== */
/*  PARTE 2: PADRÃO EAN-8                                             */
/* ================================================================== */

/* Tabelas de codificação de cada dígito (de 0 a 9) */
char *L_CODE[10] = {"0001101", "0011001", "0010011", "0111101", "0100011",
                    "0110001", "0101111", "0111011", "0110111", "0001011"};

char *R_CODE[10] = {"1110010", "1100110", "1101100", "1000010", "1011100",
                    "1001110", "1010000", "1000100", "1001000", "1110100"};

/* Calcula o dígito verificador usando os 7 primeiros dígitos do identificador */
int calcular_digito_verificador(char *id) {
    int soma = 0;

    for (int i = 0; i < 7; i++) {
        int digito = id[i] - '0';

        /* 1º, 3º, 5º e 7º dígitos (posições 0, 2, 4 e 6) têm peso 3 */
        if (i % 2 == 0) {
            soma = soma + digito * 3;
        } else {
            soma = soma + digito;
        }
    }

    /* Quanto falta para o próximo múltiplo de 10 */
    int resto = soma % 10;
    if (resto == 0) {
        return 0;
    }
    return 10 - resto;
}

/* Verifica se o identificador é válido. Retorna:
   0 = válido
   1 = tem caracteres não numéricos
   2 = não tem 8 dígitos
   3 = dígito verificador inválido */
int validar_identificador(char *id) {
    int tamanho = strlen(id);

    for (int i = 0; i < tamanho; i++) {
        if (id[i] < '0' || id[i] > '9') {
            return 1;
        }
    }

    if (tamanho != 8) {
        return 2;
    }

    if (id[7] - '0' != calcular_digito_verificador(id)) {
        return 3;
    }

    return 0;
}

/* Transforma o identificador em 67 caracteres '0' e '1' (as áreas do código).
   O vetor "areas" precisa ter 68 posições (67 + o '\0'). */
void codificar_ean8(char *id, char *areas) {
    strcpy(areas, "101");                       /* marcador inicial */

    for (int i = 0; i < 4; i++) {               /* 4 primeiros dígitos: L-code */
        strcat(areas, L_CODE[id[i] - '0']);
    }

    strcat(areas, "01010");                     /* marcador central */

    for (int i = 4; i < 8; i++) {               /* 4 últimos dígitos: R-code */
        strcat(areas, R_CODE[id[i] - '0']);
    }

    strcat(areas, "101");                       /* marcador final */
}

/* Faz o contrário: transforma as 67 áreas no identificador de 8 dígitos.
   O vetor "id" precisa ter 9 posições.
   Retorna 1 se conseguiu e 0 se as áreas não formam um código EAN-8. */
int decodificar_ean8(char *areas, char *id) {
    /* Confere os marcadores (início, centro e fim) */
    if (strncmp(areas, "101", 3) != 0) {
        return 0;
    }
    if (strncmp(areas + 31, "01010", 5) != 0) {
        return 0;
    }
    if (strncmp(areas + 64, "101", 3) != 0) {
        return 0;
    }

    /* 4 primeiros dígitos: começam na área 3, cada um ocupa 7 áreas */
    for (int i = 0; i < 4; i++) {
        char *trecho = areas + 3 + i * 7;
        int digito = -1;

        for (int d = 0; d < 10; d++) {
            if (strncmp(trecho, L_CODE[d], 7) == 0) {
                digito = d;
            }
        }

        if (digito == -1) {
            return 0;
        }
        id[i] = '0' + digito;
    }

    /* 4 últimos dígitos: começam na área 36 */
    for (int i = 0; i < 4; i++) {
        char *trecho = areas + 36 + i * 7;
        int digito = -1;

        for (int d = 0; d < 10; d++) {
            if (strncmp(trecho, R_CODE[d], 7) == 0) {
                digito = d;
            }
        }

        if (digito == -1) {
            return 0;
        }
        id[4 + i] = '0' + digito;
    }

    id[8] = '\0';
    return 1;
}

#endif
