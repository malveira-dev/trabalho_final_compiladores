/*
 * ast.c - Criacao e impressao da AST.
 */
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

No *novo_no(TipoNo tipo, int linha) {
    No *n = calloc(1, sizeof(No));
    n->tipo = tipo;
    n->linha = linha;
    n->tipo_expr = TIPO_ERRO;
    return n;
}

const char *nome_tipo(TipoDado t) {
    switch (t) {
        case TIPO_INTEIRO: return "inteiro";
        case TIPO_REAL:    return "real";
        case TIPO_TEXTO:   return "texto";
        case TIPO_LOGICO:  return "logico";
        default:           return "<erro>";
    }
}

/* Texto do operador a partir do token (ex.: T_MAIS -> "+"). */
static const char *texto_op(TipoToken op) {
    switch (op) {
        case T_MAIS: return "+";   case T_MENOS: return "-";
        case T_MULT: return "*";   case T_DIV: return "/";
        case T_MOD: return "%";    case T_IGUAL: return "=";
        case T_DIF: return "<>";   case T_MENOR: return "<";
        case T_MENOR_IG: return "<="; case T_MAIOR: return ">";
        case T_MAIOR_IG: return ">="; case T_E: return "e";
        case T_OU: return "ou";    case T_NAO: return "nao";
        default: return "?";
    }
}

static void recuo(int nivel) {
    for (int i = 0; i < nivel; i++) printf("|   ");
}

static void imprimir_no(const No *n, int nivel);

static void imprimir_lista(const char *titulo, const No *n, int nivel) {
    recuo(nivel);
    printf("%s\n", titulo);
    for (; n; n = n->prox) imprimir_no(n, nivel + 1);
}

static void imprimir_no(const No *n, int nivel) {
    if (!n) return;
    switch (n->tipo) {
    case N_PROGRAMA:
        printf("Programa '%s'\n", n->nome);
        imprimir_lista("Declaracoes", n->a, nivel + 1);
        imprimir_lista("Comandos", n->b, nivel + 1);
        break;
    case N_DECL:
        recuo(nivel); printf("Decl %s %s\n", nome_tipo(n->tipo_decl), n->nome);
        break;
    case N_ATRIB:
        recuo(nivel); printf("Atribuicao %s :=   (linha %d)\n", n->nome, n->linha);
        imprimir_no(n->a, nivel + 1);
        break;
    case N_LEIA:
        recuo(nivel); printf("Leia %s   (linha %d)\n", n->nome, n->linha);
        break;
    case N_ESCREVA:
        recuo(nivel); printf("Escreva   (linha %d)\n", n->linha);
        for (const No *x = n->a; x; x = x->prox) imprimir_no(x, nivel + 1);
        break;
    case N_SE:
        recuo(nivel); printf("Se   (linha %d)\n", n->linha);
        recuo(nivel + 1); printf("Condicao\n");
        imprimir_no(n->a, nivel + 2);
        imprimir_lista("Entao", n->b, nivel + 1);
        if (n->c) imprimir_lista("Senao", n->c, nivel + 1);
        break;
    case N_ENQUANTO:
        recuo(nivel); printf("Enquanto   (linha %d)\n", n->linha);
        recuo(nivel + 1); printf("Condicao\n");
        imprimir_no(n->a, nivel + 2);
        imprimir_lista("Faca", n->b, nivel + 1);
        break;
    case N_NUM_INT:
        recuo(nivel); printf("Inteiro %ld\n", n->ival); break;
    case N_NUM_REAL:
        recuo(nivel); printf("Real %g\n", n->rval); break;
    case N_STRING:
        recuo(nivel); printf("Texto \"%s\"\n", n->sval); break;
    case N_LOGICO:
        recuo(nivel); printf("Logico %s\n", n->ival ? "verdadeiro" : "falso"); break;
    case N_VAR:
        recuo(nivel); printf("Var %s\n", n->nome); break;
    case N_BINARIO:
        recuo(nivel); printf("Op '%s'\n", texto_op(n->op));
        imprimir_no(n->a, nivel + 1);
        imprimir_no(n->b, nivel + 1);
        break;
    case N_UNARIO:
        recuo(nivel); printf("Op unario '%s'\n", texto_op(n->op));
        imprimir_no(n->a, nivel + 1);
        break;
    }
}

void imprimir_ast(const No *raiz) { imprimir_no(raiz, 0); }
