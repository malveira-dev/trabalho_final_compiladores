/*
 * preproc.c - Passo 1: Pre-processamento.
 *
 * Implementado como uma maquina de estados finitos que le o texto
 * caractere a caractere:
 *
 *   NORMAL     -> codigo comum
 *   STRING     -> dentro de "..." (nada e alterado aqui dentro)
 *   COM_LINHA  -> dentro de um comentario  # ... ate o fim da linha
 *   COM_BLOCO  -> dentro de um comentario  / * ... * /  (pode ter varias linhas)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "preproc.h"

typedef enum { NORMAL, STRING, COM_LINHA, COM_BLOCO } Estado;

char *ler_arquivo(const char *caminho) {
    FILE *f = fopen(caminho, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long tam = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buf = malloc((size_t)tam + 1);
    if (!buf) { fclose(f); return NULL; }
    size_t lidos = fread(buf, 1, (size_t)tam, f);
    buf[lidos] = '\0';
    fclose(f);
    return buf;
}

char *preprocessar(const char *fonte) {
    size_t n = strlen(fonte);
    /* A saida nunca e maior que a entrada (+1 para o '\0'). */
    char *saida = malloc(n + 1);
    size_t j = 0;

    Estado estado = NORMAL;
    int linha = 1;
    int linha_inicio_bloco = 0;   /* para a mensagem de erro de bloco aberto */
    int linha_inicio_string = 0;
    int espaco_pendente = 0;      /* vimos espaco(s) que talvez virem UM espaco */
    int inicio_de_linha = 1;      /* ainda nao escrevemos nada na linha atual */

    /* Pula o BOM do UTF-8, se o editor tiver salvo o arquivo com ele. */
    size_t i = 0;
    if (n >= 3 && (unsigned char)fonte[0] == 0xEF &&
        (unsigned char)fonte[1] == 0xBB && (unsigned char)fonte[2] == 0xBF)
        i = 3;

    for (; i < n; i++) {
        char c = fonte[i];
        char prox = (i + 1 < n) ? fonte[i + 1] : '\0';

        if (c == '\r') continue;  /* normaliza finais de linha do Windows */

        switch (estado) {
        case NORMAL:
            if (c == '\n') {
                /* espacos no fim da linha sao descartados */
                saida[j++] = '\n';
                linha++;
                espaco_pendente = 0;
                inicio_de_linha = 1;
            } else if (c == ' ' || c == '\t') {
                espaco_pendente = 1;
            } else if (c == '#') {
                estado = COM_LINHA;
                espaco_pendente = 1;
            } else if (c == '/' && prox == '*') {
                estado = COM_BLOCO;
                linha_inicio_bloco = linha;
                espaco_pendente = 1;  /* a/ * x * /b  ->  "a b" */
                i++;                  /* consome o '*' */
            } else {
                if (espaco_pendente && !inicio_de_linha) saida[j++] = ' ';
                espaco_pendente = 0;
                inicio_de_linha = 0;
                saida[j++] = c;
                if (c == '"') {
                    estado = STRING;
                    linha_inicio_string = linha;
                }
            }
            break;

        case STRING:
            if (c == '\n') {
                fprintf(stderr,
                        "Erro de pré-processamento [linha %d]: string não fechada "
                        "(falta o '\"' antes do fim da linha)\n", linha_inicio_string);
                free(saida);
                return NULL;
            }
            saida[j++] = c;           /* copia sem alterar nada */
            if (c == '"') estado = NORMAL;
            break;

        case COM_LINHA:
            if (c == '\n') {          /* o comentario termina; a quebra fica */
                estado = NORMAL;
                saida[j++] = '\n';
                linha++;
                espaco_pendente = 0;
                inicio_de_linha = 1;
            }
            break;

        case COM_BLOCO:
            if (c == '*' && prox == '/') {
                estado = NORMAL;
                i++;                  /* consome a '/' */
            } else if (c == '\n') {   /* mantem as quebras de linha */
                saida[j++] = '\n';
                linha++;
                espaco_pendente = 0;
                inicio_de_linha = 1;
            }
            break;
        }
    }

    if (estado == COM_BLOCO) {
        fprintf(stderr,
                "Erro de pré-processamento [linha %d]: comentário de bloco '/*' "
                "aberto e nunca fechado com '*/'\n", linha_inicio_bloco);
        free(saida);
        return NULL;
    }
    if (estado == STRING) {
        fprintf(stderr,
                "Erro de pré-processamento [linha %d]: string não fechada\n",
                linha_inicio_string);
        free(saida);
        return NULL;
    }

    saida[j] = '\0';
    return saida;
}
