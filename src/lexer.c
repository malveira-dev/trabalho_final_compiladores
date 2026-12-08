/*
 * lexer.c - Passo 2: Analisador lexico.
 *
 * Funciona como um automato finito deterministico escrito "a mao":
 * olhando o caractere atual (e as vezes o proximo), decide qual
 * padrao esta comecando e consome o lexema inteiro:
 *
 *   letra|_  (letra|digito|_)*      -> identificador ou palavra reservada
 *   digito+                         -> T_NUM_INT
 *   digito+ . digito+               -> T_NUM_REAL
 *   " qualquer-coisa-menos-aspas "  -> T_STRING
 *   :=  <=  >=  <>                  -> operadores de 2 caracteres
 *   + - * / % = < > ; , ( ) .       -> operadores/delimitadores de 1 caractere
 *   qualquer outro caractere        -> ERRO LEXICO
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

/* ------------------------------------------------------------------ */
/* Tabela de palavras reservadas                                       */
/* ------------------------------------------------------------------ */
typedef struct { const char *texto; TipoToken tipo; } PalavraReservada;

static const PalavraReservada RESERVADAS[] = {
    {"programa", T_PROGRAMA}, {"inicio", T_INICIO},   {"fim", T_FIM},
    {"inteiro", T_INTEIRO},   {"real", T_REAL},       {"texto", T_TEXTO},
    {"logico", T_LOGICO},     {"leia", T_LEIA},       {"escreva", T_ESCREVA},
    {"se", T_SE},             {"entao", T_ENTAO},     {"senao", T_SENAO},
    {"fimse", T_FIMSE},       {"enquanto", T_ENQUANTO}, {"faca", T_FACA},
    {"fimenquanto", T_FIMENQUANTO},
    {"e", T_E},               {"ou", T_OU},           {"nao", T_NAO},
    {"verdadeiro", T_VERDADEIRO}, {"falso", T_FALSO},
};
#define QTD_RESERVADAS (int)(sizeof(RESERVADAS) / sizeof(RESERVADAS[0]))

/* ------------------------------------------------------------------ */
/* Nomes, categorias e descricoes dos tokens (para impressao e erros)  */
/* ------------------------------------------------------------------ */
static const char *NOMES[] = {
    "T_PROGRAMA", "T_INICIO", "T_FIM",
    "T_INTEIRO", "T_REAL", "T_TEXTO", "T_LOGICO",
    "T_LEIA", "T_ESCREVA",
    "T_SE", "T_ENTAO", "T_SENAO", "T_FIMSE",
    "T_ENQUANTO", "T_FACA", "T_FIMENQUANTO",
    "T_E", "T_OU", "T_NAO",
    "T_VERDADEIRO", "T_FALSO",
    "T_ID", "T_NUM_INT", "T_NUM_REAL", "T_STRING",
    "T_ATRIB",
    "T_MAIS", "T_MENOS", "T_MULT", "T_DIV", "T_MOD",
    "T_IGUAL", "T_DIF",
    "T_MENOR", "T_MENOR_IG", "T_MAIOR", "T_MAIOR_IG",
    "T_PV", "T_VIRG", "T_ABRE_PAR", "T_FECHA_PAR", "T_PONTO",
    "T_EOF"
};

static const char *DESCRICOES[] = {
    "'programa'", "'inicio'", "'fim'",
    "'inteiro'", "'real'", "'texto'", "'logico'",
    "'leia'", "'escreva'",
    "'se'", "'entao'", "'senao'", "'fimse'",
    "'enquanto'", "'faca'", "'fimenquanto'",
    "'e'", "'ou'", "'nao'",
    "'verdadeiro'", "'falso'",
    "identificador", "número inteiro", "número real", "texto entre aspas",
    "':='",
    "'+'", "'-'", "'*'", "'/'", "'%'",
    "'='", "'<>'",
    "'<'", "'<='", "'>'", "'>='",
    "';'", "','", "'('", "')'", "'.'",
    "fim do arquivo"
};

const char *nome_token(TipoToken t)      { return NOMES[t]; }
const char *descricao_token(TipoToken t) { return DESCRICOES[t]; }

const char *categoria_token(TipoToken t) {
    if (t <= T_FALSO)                     return "palavra reservada";
    if (t == T_ID)                        return "identificador";
    if (t == T_NUM_INT || t == T_NUM_REAL) return "número";
    if (t == T_STRING)                    return "literal de texto";
    if (t >= T_ATRIB && t <= T_MAIOR_IG)  return "operador";
    if (t >= T_PV && t <= T_PONTO)        return "delimitador";
    return "fim";
}

/* ------------------------------------------------------------------ */
/* Funcoes auxiliares                                                  */
/* ------------------------------------------------------------------ */
static char *copia_trecho(const char *ini, size_t tam) {
    char *s = malloc(tam + 1);
    memcpy(s, ini, tam);
    s[tam] = '\0';
    return s;
}

static void adicionar(ListaTokens *l, TipoToken tipo, char *lexema, int linha) {
    if (l->qtd == l->cap) {
        l->cap = l->cap ? l->cap * 2 : 64;
        l->itens = realloc(l->itens, sizeof(Token) * (size_t)l->cap);
    }
    l->itens[l->qtd].tipo = tipo;
    l->itens[l->qtd].lexema = lexema;
    l->itens[l->qtd].linha = linha;
    l->qtd++;
}

static int eh_inicio_id(char c) { return isalpha((unsigned char)c) || c == '_'; }
static int eh_parte_id(char c)  { return isalnum((unsigned char)c) || c == '_'; }

static TipoToken buscar_reservada(const char *lexema) {
    for (int k = 0; k < QTD_RESERVADAS; k++)
        if (strcmp(RESERVADAS[k].texto, lexema) == 0)
            return RESERVADAS[k].tipo;
    return T_ID;
}

/* ------------------------------------------------------------------ */
/* Analisador lexico                                                   */
/* ------------------------------------------------------------------ */
ListaTokens analisar_lexico(const char *texto, int *erros) {
    ListaTokens lista = {NULL, 0, 0};
    const char *p = texto;
    int linha = 1;
    *erros = 0;

    while (*p) {
        char c = *p;

        /* espacos e quebras de linha apenas separam tokens */
        if (c == '\n') { linha++; p++; continue; }
        if (c == ' ' || c == '\t') { p++; continue; }

        /* identificador ou palavra reservada */
        if (eh_inicio_id(c)) {
            const char *ini = p;
            while (eh_parte_id(*p)) p++;
            char *lex = copia_trecho(ini, (size_t)(p - ini));
            adicionar(&lista, buscar_reservada(lex), lex, linha);
            continue;
        }

        /* numero inteiro ou real */
        if (isdigit((unsigned char)c)) {
            const char *ini = p;
            TipoToken tipo = T_NUM_INT;
            while (isdigit((unsigned char)*p)) p++;
            if (*p == '.' && isdigit((unsigned char)p[1])) {  /* parte decimal */
                tipo = T_NUM_REAL;
                p++;
                while (isdigit((unsigned char)*p)) p++;
            }
            if (eh_parte_id(*p)) {
                /* ex.: 12abc -> numero colado em letras e invalido */
                while (eh_parte_id(*p)) p++;
                char *lex = copia_trecho(ini, (size_t)(p - ini));
                fprintf(stderr, "Erro léxico [linha %d]: número malformado '%s'\n",
                        linha, lex);
                free(lex);
                (*erros)++;
                continue;
            }
            adicionar(&lista, tipo, copia_trecho(ini, (size_t)(p - ini)), linha);
            continue;
        }

        /* literal de texto: "..." (o pre-processador ja garantiu o fechamento) */
        if (c == '"') {
            const char *ini = ++p;
            while (*p && *p != '"' && *p != '\n') p++;
            if (*p != '"') {
                fprintf(stderr, "Erro léxico [linha %d]: string não fechada\n", linha);
                (*erros)++;
                continue;
            }
            adicionar(&lista, T_STRING, copia_trecho(ini, (size_t)(p - ini)), linha);
            p++;  /* pula a aspa final */
            continue;
        }

        /* operadores de dois caracteres (olha o proximo caractere) */
        char d = p[1];
        TipoToken duplo = T_EOF;
        if (c == ':' && d == '=') duplo = T_ATRIB;
        else if (c == '<' && d == '=') duplo = T_MENOR_IG;
        else if (c == '>' && d == '=') duplo = T_MAIOR_IG;
        else if (c == '<' && d == '>') duplo = T_DIF;
        if (duplo != T_EOF) {
            adicionar(&lista, duplo, copia_trecho(p, 2), linha);
            p += 2;
            continue;
        }

        /* operadores e delimitadores de um caractere */
        TipoToken simples = T_EOF;
        switch (c) {
            case '+': simples = T_MAIS;      break;
            case '-': simples = T_MENOS;     break;
            case '*': simples = T_MULT;      break;
            case '/': simples = T_DIV;       break;
            case '%': simples = T_MOD;       break;
            case '=': simples = T_IGUAL;     break;
            case '<': simples = T_MENOR;     break;
            case '>': simples = T_MAIOR;     break;
            case ';': simples = T_PV;        break;
            case ',': simples = T_VIRG;      break;
            case '(': simples = T_ABRE_PAR;  break;
            case ')': simples = T_FECHA_PAR; break;
            case '.': simples = T_PONTO;     break;
            default: break;
        }
        if (simples != T_EOF) {
            adicionar(&lista, simples, copia_trecho(p, 1), linha);
            p++;
            continue;
        }

        /* nenhum padrao reconheceu o caractere: ERRO LEXICO.
         * Se for um caractere UTF-8 de varios bytes (ex.: 'ç', 'ã'),
         * consome todos os bytes para mostrar o simbolo inteiro. */
        {
            const char *ini = p;
            p++;
            if ((unsigned char)c >= 0xC0)
                while (((unsigned char)*p & 0xC0) == 0x80) p++;
            char *sim = copia_trecho(ini, (size_t)(p - ini));
            if (c == ':')
                fprintf(stderr, "Erro léxico [linha %d]: símbolo inválido ':' "
                        "(você quis dizer ':=' ?)\n", linha);
            else
                fprintf(stderr, "Erro léxico [linha %d]: símbolo inválido '%s'\n",
                        linha, sim);
            free(sim);
            (*erros)++;
        }
    }

    adicionar(&lista, T_EOF, copia_trecho("", 0), linha);
    return lista;
}

void imprimir_tokens(const ListaTokens *lista) {
    printf("%-6s %-15s %-19s %s\n", "LINHA", "TOKEN", "CATEGORIA", "LEXEMA");
    printf("------ --------------- ------------------- --------------------\n");
    for (int i = 0; i < lista->qtd; i++) {
        const Token *t = &lista->itens[i];
        const char *cat = categoria_token(t->tipo);
        /* acentos ocupam 2 bytes em UTF-8: compensa no alinhamento */
        int extra = 0;
        for (const char *s = cat; *s; s++) if (((unsigned char)*s & 0xC0) == 0x80) extra++;
        if (t->tipo == T_STRING)
            printf("%-6d %-15s %-*s \"%s\"\n", t->linha, nome_token(t->tipo), 19 + extra, cat, t->lexema);
        else
            printf("%-6d %-15s %-*s %s\n", t->linha, nome_token(t->tipo), 19 + extra, cat, t->lexema);
    }
}
