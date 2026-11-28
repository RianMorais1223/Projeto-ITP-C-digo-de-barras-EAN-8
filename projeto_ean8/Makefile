# Cada programa é compilado separadamente
all: gerar_ean8 extrair_ean8

gerar_ean8: gerar_ean8.c compartilhado.h
	gcc -Wall -o gerar_ean8 gerar_ean8.c

extrair_ean8: extrair_ean8.c compartilhado.h
	gcc -Wall -o extrair_ean8 extrair_ean8.c

clean:
	rm -f gerar_ean8 extrair_ean8
