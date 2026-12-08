/*
 * ast.h - Arvore Sintatica Abstrata (AST) produzida pelo parser.
 */
#ifndef AST_H
#define AST_H

#include "lexer.h"

/* Tipos de dados da linguagem (usados pelo semantico e pelo interpretador). */
typedef enum { TIPO_INTEIRO, TIPO_REAL, TIPO_TEXTO, TIPO_LOGICO, TIPO_ERRO } TipoDado;

typedef enum {
    N_PROGRAMA,   /* nome; a = declaracoes; b = comandos            */
    N_DECL,       /* nome; tipo_decl                                 */
    N_ATRIB,      /* nome := a                                       */
    N_LEIA,       /* leia(nome)                                      */
    N_ESCREVA,    /* escreva(a, a->prox, ...)                        */
    N_SE,         /* se a entao b senao c fimse                      */
    N_ENQUANTO,   /* enquanto a faca b fimenquanto                   */
    N_NUM_INT,    /* ival                                            */
    N_NUM_REAL,   /* rval                                            */
    N_STRING,     /* sval                                            */
    N_LOGICO,     /* ival (1 = verdadeiro, 0 = falso)                */
    N_VAR,        /* nome                                            */
    N_BINARIO,    /* a op b                                          */
    N_UNARIO      /* op a                                            */
} TipoNo;

typedef struct No {
    TipoNo tipo;
    int linha;

    char *nome;          /* identificador (variavel ou nome do programa) */
    TipoToken op;        /* operador (N_BINARIO / N_UNARIO)              */
    long ival;           /* literal inteiro / logico                     */
    double rval;         /* literal real                                 */
    char *sval;          /* literal de texto                             */
    TipoDado tipo_decl;  /* tipo declarado (N_DECL)                      */

    struct No *a, *b, *c;  /* filhos                                     */
    struct No *prox;       /* proximo elemento em listas                 */

    TipoDado tipo_expr;  /* tipo calculado pelo analisador semantico     */
} No;

No *novo_no(TipoNo tipo, int linha);
const char *nome_tipo(TipoDado t);
void imprimir_ast(const No *raiz);

#endif
