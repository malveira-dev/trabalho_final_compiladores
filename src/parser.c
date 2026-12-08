/*
 * parser.c - Passo 3 (Parte A): Analisador sintatico.
 *
 * Metodo: DESCENDENTE RECURSIVO (preditivo, LL(1)).
 * Cada nao-terminal da gramatica vira uma funcao. Olhando apenas o token
 * atual (1 token de lookahead) a funcao decide qual producao aplicar.
 *
 * Gramatica (EBNF) - ver docs/GRAMATICA.md:
 *
 *   programa  -> 'programa' ID ';' decls 'inicio' cmds 'fim' '.'
 *   decls     -> { decl }
 *   decl      -> tipo ID { ',' ID } ';'
 *   tipo      -> 'inteiro' | 'real' | 'texto' | 'logico'
 *   cmds      -> { cmd }
 *   cmd       -> atrib | leitura | escrita | se | enquanto
 *   atrib     -> ID ':=' expr ';'
 *   leitura   -> 'leia' '(' ID ')' ';'
 *   escrita   -> 'escreva' '(' expr { ',' expr } ')' ';'
 *   se        -> 'se' expr 'entao' cmds [ 'senao' cmds ] 'fimse'
 *   enquanto  -> 'enquanto' expr 'faca' cmds 'fimenquanto'
 *   expr      -> exprE { 'ou' exprE }
 *   exprE     -> exprRel { 'e' exprRel }
 *   exprRel   -> exprAd [ opRel exprAd ]
 *   exprAd    -> termo { ('+' | '-') termo }
 *   termo     -> fator { ('*' | '/' | '%') fator }
 *   fator     -> NUM_INT | NUM_REAL | STRING | 'verdadeiro' | 'falso'
 *              | ID | '(' expr ')' | '-' fator | 'nao' fator
 *   opRel     -> '=' | '<>' | '<' | '<=' | '>' | '>='
 *
 * A precedencia dos operadores fica codificada na propria gramatica:
 * quanto mais "embaixo" (mais perto de fator), maior a precedencia.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include "parser.h"

/* Estado do parser */
static const ListaTokens *toks;
static int pos;                 /* indice do token atual (lookahead) */
static jmp_buf ponto_de_erro;   /* para abortar ao primeiro erro     */

static Token *atual(void)    { return &toks->itens[pos]; }
static Token *anterior(void) { return &toks->itens[pos > 0 ? pos - 1 : 0]; }
static int verifica(TipoToken t) { return atual()->tipo == t; }

static void avancar(void) {
    if (atual()->tipo != T_EOF) pos++;
}

/* Mostra como o token encontrado aparece no codigo. */
static void mostrar_encontrado(const Token *t) {
    if (t->tipo == T_EOF)         fprintf(stderr, "fim do arquivo");
    else if (t->tipo == T_STRING) fprintf(stderr, "\"%s\"", t->lexema);
    else                          fprintf(stderr, "'%s'", t->lexema);
}

/* Emite um erro sintatico e aborta a analise. */
static void erro(const char *esperado) {
    Token *t = atual();
    int linha = t->linha;
    int usa_anterior = 0;

    /* Quando falta ';', ')' ou '.' o erro "pertence" a linha do token
     * anterior (o usuario esqueceu de fechar a linha de cima). */
    if (pos > 0 && (strcmp(esperado, "';'") == 0 || strcmp(esperado, "')'") == 0 ||
                    strcmp(esperado, "'.'") == 0)) {
        linha = anterior()->linha;
        usa_anterior = 1;
    }

    fprintf(stderr, "Erro sintático [linha %d]: esperado %s", linha, esperado);
    if (usa_anterior) fprintf(stderr, " depois de '%s'", anterior()->lexema);
    fprintf(stderr, ", mas foi encontrado ");
    mostrar_encontrado(t);
    fprintf(stderr, "\n");
    longjmp(ponto_de_erro, 1);
}

/* Consome o token esperado ou gera erro. Devolve o token consumido. */
static Token *consumir(TipoToken t) {
    if (!verifica(t)) erro(descricao_token(t));
    Token *tk = atual();
    avancar();
    return tk;
}

/* Copia de string (strdup nao e padrao C99). */
static char *dup(const char *s) {
    char *r = malloc(strlen(s) + 1);
    strcpy(r, s);
    return r;
}

/* Prototipos (as funcoes sao mutuamente recursivas) */
static No *programa(void);
static No *decls(void);
static No *decl(void);
static TipoDado tipo(void);
static No *cmds(void);
static No *cmd(void);
static No *expr(void);
static No *exprE(void);
static No *exprRel(void);
static No *exprAd(void);
static No *termo(void);
static No *fator(void);

/* FIRST(cmd): tokens que podem iniciar um comando */
static int inicio_de_comando(void) {
    TipoToken t = atual()->tipo;
    return t == T_ID || t == T_LEIA || t == T_ESCREVA || t == T_SE || t == T_ENQUANTO;
}

static int inicio_de_tipo(void) {
    TipoToken t = atual()->tipo;
    return t == T_INTEIRO || t == T_REAL || t == T_TEXTO || t == T_LOGICO;
}

/* Fecha uma lista de comandos: se o token nao for o terminador esperado,
 * a mensagem explica que poderia ser um comando OU o terminador. */
static void fechar_bloco(TipoToken terminador) {
    if (!verifica(terminador)) {
        char msg[96];
        sprintf(msg, "um comando ou %s", descricao_token(terminador));
        erro(msg);
    }
    avancar();
}

/* programa -> 'programa' ID ';' decls 'inicio' cmds 'fim' '.' */
static No *programa(void) {
    No *n = novo_no(N_PROGRAMA, atual()->linha);
    consumir(T_PROGRAMA);
    n->nome = dup(consumir(T_ID)->lexema);
    consumir(T_PV);
    n->a = decls();
    if (!verifica(T_INICIO)) erro("uma declaração (inteiro, real, texto, logico) ou 'inicio'");
    avancar();
    n->b = cmds();
    fechar_bloco(T_FIM);
    consumir(T_PONTO);
    if (!verifica(T_EOF)) erro("fim do arquivo após 'fim.'");
    return n;
}

/* decls -> { decl }      (concatena as listas de cada declaracao) */
static No *decls(void) {
    No *primeiro = NULL, *ultimo = NULL;
    while (inicio_de_tipo()) {
        No *lista = decl();
        if (!primeiro) primeiro = lista; else ultimo->prox = lista;
        ultimo = lista;
        while (ultimo->prox) ultimo = ultimo->prox;
    }
    return primeiro;
}

/* decl -> tipo ID { ',' ID } ';'   (gera um no N_DECL por variavel) */
static No *decl(void) {
    TipoDado t = tipo();
    No *primeiro = NULL, *ultimo = NULL;
    for (;;) {
        Token *id = consumir(T_ID);
        No *d = novo_no(N_DECL, id->linha);
        d->nome = dup(id->lexema);
        d->tipo_decl = t;
        if (!primeiro) primeiro = d; else ultimo->prox = d;
        ultimo = d;
        if (!verifica(T_VIRG)) break;   /* sem ',' -> acabou a lista */
        avancar();                      /* consome a ',' */
    }
    consumir(T_PV);
    return primeiro;
}

/* tipo -> 'inteiro' | 'real' | 'texto' | 'logico' */
static TipoDado tipo(void) {
    TipoToken t = atual()->tipo;
    avancar();
    switch (t) {
        case T_INTEIRO: return TIPO_INTEIRO;
        case T_REAL:    return TIPO_REAL;
        case T_TEXTO:   return TIPO_TEXTO;
        default:        return TIPO_LOGICO;
    }
}

/* cmds -> { cmd } */
static No *cmds(void) {
    No *primeiro = NULL, *ultimo = NULL;
    while (inicio_de_comando()) {
        No *c = cmd();
        if (!primeiro) primeiro = c; else ultimo->prox = c;
        ultimo = c;
    }
    return primeiro;
}

/* cmd -> atrib | leitura | escrita | se | enquanto
 * A escolha da producao e feita pelo token atual (LL(1)). */
static No *cmd(void) {
    Token *t = atual();
    No *n;

    switch (t->tipo) {
    case T_ID:                              /* ID ':=' expr ';' */
        n = novo_no(N_ATRIB, t->linha);
        n->nome = dup(t->lexema);
        avancar();
        consumir(T_ATRIB);
        n->a = expr();
        consumir(T_PV);
        return n;

    case T_LEIA:                            /* 'leia' '(' ID ')' ';' */
        n = novo_no(N_LEIA, t->linha);
        avancar();
        consumir(T_ABRE_PAR);
        n->nome = dup(consumir(T_ID)->lexema);
        consumir(T_FECHA_PAR);
        consumir(T_PV);
        return n;

    case T_ESCREVA: {                       /* 'escreva' '(' expr {',' expr} ')' ';' */
        n = novo_no(N_ESCREVA, t->linha);
        avancar();
        consumir(T_ABRE_PAR);
        No *ultimo = n->a = expr();
        while (verifica(T_VIRG)) {
            avancar();
            ultimo = ultimo->prox = expr();
        }
        consumir(T_FECHA_PAR);
        consumir(T_PV);
        return n;
    }

    case T_SE:                              /* 'se' expr 'entao' cmds ['senao' cmds] 'fimse' */
        n = novo_no(N_SE, t->linha);
        avancar();
        n->a = expr();
        consumir(T_ENTAO);
        n->b = cmds();
        if (verifica(T_SENAO)) {
            avancar();
            n->c = cmds();
            fechar_bloco(T_FIMSE);
        } else if (!verifica(T_FIMSE)) {
            erro("um comando, 'senao' ou 'fimse'");
        } else {
            avancar();
        }
        return n;

    case T_ENQUANTO:                        /* 'enquanto' expr 'faca' cmds 'fimenquanto' */
        n = novo_no(N_ENQUANTO, t->linha);
        avancar();
        n->a = expr();
        consumir(T_FACA);
        n->b = cmds();
        fechar_bloco(T_FIMENQUANTO);
        return n;

    default:
        erro("um comando");
        return NULL;
    }
}

/* Cria um no binario a partir do operador que acabou de ser lido. */
static No *binario(TipoToken op, int linha, No *esq, No *dir) {
    No *n = novo_no(N_BINARIO, linha);
    n->op = op;
    n->a = esq;
    n->b = dir;
    return n;
}

/* expr -> exprE { 'ou' exprE } */
static No *expr(void) {
    No *esq = exprE();
    while (verifica(T_OU)) {
        Token *op = atual(); avancar();
        esq = binario(op->tipo, op->linha, esq, exprE());
    }
    return esq;
}

/* exprE -> exprRel { 'e' exprRel } */
static No *exprE(void) {
    No *esq = exprRel();
    while (verifica(T_E)) {
        Token *op = atual(); avancar();
        esq = binario(op->tipo, op->linha, esq, exprRel());
    }
    return esq;
}

/* exprRel -> exprAd [ opRel exprAd ]   (relacionais nao sao associativos) */
static No *exprRel(void) {
    No *esq = exprAd();
    TipoToken t = atual()->tipo;
    if (t == T_IGUAL || t == T_DIF || t == T_MENOR || t == T_MENOR_IG ||
        t == T_MAIOR || t == T_MAIOR_IG) {
        Token *op = atual(); avancar();
        esq = binario(op->tipo, op->linha, esq, exprAd());
    }
    return esq;
}

/* exprAd -> termo { ('+' | '-') termo } */
static No *exprAd(void) {
    No *esq = termo();
    while (verifica(T_MAIS) || verifica(T_MENOS)) {
        Token *op = atual(); avancar();
        esq = binario(op->tipo, op->linha, esq, termo());
    }
    return esq;
}

/* termo -> fator { ('*' | '/' | '%') fator } */
static No *termo(void) {
    No *esq = fator();
    while (verifica(T_MULT) || verifica(T_DIV) || verifica(T_MOD)) {
        Token *op = atual(); avancar();
        esq = binario(op->tipo, op->linha, esq, fator());
    }
    return esq;
}

/* fator -> NUM_INT | NUM_REAL | STRING | 'verdadeiro' | 'falso'
 *        | ID | '(' expr ')' | '-' fator | 'nao' fator */
static No *fator(void) {
    Token *t = atual();
    No *n;
    switch (t->tipo) {
    case T_NUM_INT:
        n = novo_no(N_NUM_INT, t->linha);
        n->ival = strtol(t->lexema, NULL, 10);
        avancar();
        return n;
    case T_NUM_REAL:
        n = novo_no(N_NUM_REAL, t->linha);
        n->rval = strtod(t->lexema, NULL);
        avancar();
        return n;
    case T_STRING:
        n = novo_no(N_STRING, t->linha);
        n->sval = dup(t->lexema);
        avancar();
        return n;
    case T_VERDADEIRO:
    case T_FALSO:
        n = novo_no(N_LOGICO, t->linha);
        n->ival = (t->tipo == T_VERDADEIRO);
        avancar();
        return n;
    case T_ID:
        n = novo_no(N_VAR, t->linha);
        n->nome = dup(t->lexema);
        avancar();
        return n;
    case T_ABRE_PAR:
        avancar();
        n = expr();
        consumir(T_FECHA_PAR);
        return n;
    case T_MENOS:
    case T_NAO:
        n = novo_no(N_UNARIO, t->linha);
        n->op = t->tipo;
        avancar();
        n->a = fator();
        return n;
    default:
        erro("uma expressão (número, texto, variável, '(' ...)");
        return NULL;
    }
}

No *analisar_sintatico(const ListaTokens *tokens) {
    toks = tokens;
    pos = 0;
    if (setjmp(ponto_de_erro) != 0)
        return NULL;            /* chegamos aqui via longjmp em erro() */
    return programa();
}
