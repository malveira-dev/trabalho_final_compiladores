/*
 * lexer.h - Passo 2: Analisador lexico da MiniPort.
 */
#ifndef LEXER_H
#define LEXER_H

typedef enum {
    /* ---- palavras reservadas ---- */
    T_PROGRAMA, T_INICIO, T_FIM,
    T_INTEIRO, T_REAL, T_TEXTO, T_LOGICO,
    T_LEIA, T_ESCREVA,
    T_SE, T_ENTAO, T_SENAO, T_FIMSE,
    T_ENQUANTO, T_FACA, T_FIMENQUANTO,
    T_E, T_OU, T_NAO,
    T_VERDADEIRO, T_FALSO,

    /* ---- identificadores e literais ---- */
    T_ID, T_NUM_INT, T_NUM_REAL, T_STRING,

    /* ---- operadores ---- */
    T_ATRIB,                                   /* :=  */
    T_MAIS, T_MENOS, T_MULT, T_DIV, T_MOD,     /* + - * / %  */
    T_IGUAL, T_DIF,                            /* = <>  */
    T_MENOR, T_MENOR_IG, T_MAIOR, T_MAIOR_IG,  /* < <= > >=  */

    /* ---- delimitadores ---- */
    T_PV, T_VIRG, T_ABRE_PAR, T_FECHA_PAR, T_PONTO,   /* ; , ( ) .  */

    T_EOF                                      /* fim da entrada */
} TipoToken;

typedef struct {
    TipoToken tipo;
    char *lexema;   /* texto exato reconhecido (strings: sem as aspas) */
    int linha;
} Token;

typedef struct {
    Token *itens;
    int qtd;
    int cap;
} ListaTokens;

/*
 * Transforma o texto pre-processado em uma lista de tokens.
 * Erros lexicos sao impressos e contados em *erros; a analise continua
 * ate o fim para relatar todos eles.
 */
ListaTokens analisar_lexico(const char *texto, int *erros);

/* Nome do token (ex.: "T_ATRIB") e categoria (ex.: "operador"). */
const char *nome_token(TipoToken t);
const char *categoria_token(TipoToken t);

/* Descricao amigavel para mensagens de erro (ex.: "';'", "identificador"). */
const char *descricao_token(TipoToken t);

void imprimir_tokens(const ListaTokens *lista);

#endif
