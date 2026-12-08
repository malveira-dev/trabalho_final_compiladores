/*
 * semantic.c - Passo 3 (Parte B): Analisador semantico.
 *
 * O parser so garante a FORMA do programa (sintaxe). Aqui verificamos o
 * SIGNIFICADO: um programa como
 *
 *     inteiro x;
 *     inicio  x := "ola";  fim.
 *
 * e sintaticamente valido (ID ':=' expr ';'), mas nao faz sentido guardar
 * um texto numa variavel inteira -> ERRO SEMANTICO.
 *
 * Estruturas usadas:
 *   - Tabela de simbolos: vetor com (nome, tipo, linha da declaracao).
 *   - Cada expressao recebe um tipo (campo tipo_expr da AST), calculado
 *     de baixo para cima (das folhas para a raiz).
 *   - TIPO_ERRO evita "erros em cascata": se um operando ja deu erro, a
 *     expressao que o contem nao gera uma segunda mensagem.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantic.h"

/* ------------------------------------------------------------------ */
/* Tabela de simbolos                                                  */
/* ------------------------------------------------------------------ */
typedef struct {
    const char *nome;
    TipoDado tipo;
    int linha;
} Simbolo;

#define MAX_SIMBOLOS 256
static Simbolo tabela[MAX_SIMBOLOS];
static int qtd_simbolos;
static int qtd_erros;

static Simbolo *buscar(const char *nome) {
    for (int i = 0; i < qtd_simbolos; i++)
        if (strcmp(tabela[i].nome, nome) == 0) return &tabela[i];
    return NULL;
}

static void erro_sem(int linha, const char *msg) {
    fprintf(stderr, "Erro semântico [linha %d]: %s\n", linha, msg);
    qtd_erros++;
}

static int eh_numerico(TipoDado t) { return t == TIPO_INTEIRO || t == TIPO_REAL; }

/* ------------------------------------------------------------------ */
/* REGRA 1: declaracao duplicada                                       */
/* ------------------------------------------------------------------ */
static void declarar(No *d) {
    char msg[256];
    Simbolo *s = buscar(d->nome);
    if (s) {
        sprintf(msg, "variável '%s' já foi declarada na linha %d", d->nome, s->linha);
        erro_sem(d->linha, msg);
        return;
    }
    if (qtd_simbolos == MAX_SIMBOLOS) {
        erro_sem(d->linha, "variáveis demais");
        return;
    }
    tabela[qtd_simbolos].nome = d->nome;
    tabela[qtd_simbolos].tipo = d->tipo_decl;
    tabela[qtd_simbolos].linha = d->linha;
    qtd_simbolos++;
}

/* ------------------------------------------------------------------ */
/* REGRA 2: variavel nao declarada                                     */
/* ------------------------------------------------------------------ */
static Simbolo *usar(const char *nome, int linha) {
    Simbolo *s = buscar(nome);
    if (!s) {
        char msg[256];
        sprintf(msg, "variável '%s' não foi declarada", nome);
        erro_sem(linha, msg);
    }
    return s;
}

/* ------------------------------------------------------------------ */
/* REGRA 4: tipo das expressoes / compatibilidade dos operandos        */
/* ------------------------------------------------------------------ */
static const char *simbolo_op(TipoToken op) {
    switch (op) {
        case T_MAIS: return "+";  case T_MENOS: return "-";
        case T_MULT: return "*";  case T_DIV: return "/";
        case T_MOD: return "%";   case T_IGUAL: return "=";
        case T_DIF: return "<>";  case T_MENOR: return "<";
        case T_MENOR_IG: return "<="; case T_MAIOR: return ">";
        case T_MAIOR_IG: return ">="; case T_E: return "e";
        case T_OU: return "ou";   case T_NAO: return "nao";
        default: return "?";
    }
}

static void erro_operandos(No *n, TipoDado a, TipoDado b) {
    char msg[256];
    sprintf(msg, "operador '%s' não pode ser usado entre %s e %s",
            simbolo_op(n->op), nome_tipo(a), nome_tipo(b));
    erro_sem(n->linha, msg);
}

static TipoDado tipo_expr(No *n) {
    TipoDado ta, tb, r = TIPO_ERRO;
    char msg[256];

    switch (n->tipo) {
    case N_NUM_INT:  r = TIPO_INTEIRO; break;
    case N_NUM_REAL: r = TIPO_REAL;    break;
    case N_STRING:   r = TIPO_TEXTO;   break;
    case N_LOGICO:   r = TIPO_LOGICO;  break;

    case N_VAR: {
        Simbolo *s = usar(n->nome, n->linha);
        r = s ? s->tipo : TIPO_ERRO;
        break;
    }

    case N_UNARIO:
        ta = tipo_expr(n->a);
        if (ta == TIPO_ERRO) break;
        if (n->op == T_MENOS && eh_numerico(ta)) r = ta;
        else if (n->op == T_NAO && ta == TIPO_LOGICO) r = TIPO_LOGICO;
        else {
            sprintf(msg, "operador '%s' não pode ser aplicado a %s",
                    simbolo_op(n->op), nome_tipo(ta));
            erro_sem(n->linha, msg);
        }
        break;

    case N_BINARIO:
        ta = tipo_expr(n->a);
        tb = tipo_expr(n->b);
        if (ta == TIPO_ERRO || tb == TIPO_ERRO) break;   /* evita cascata */

        switch (n->op) {
        case T_MAIS:
            if (ta == TIPO_TEXTO && tb == TIPO_TEXTO) { r = TIPO_TEXTO; break; } /* concatenacao */
            /* fallthrough: senao, se comporta como os outros aritmeticos */
        case T_MENOS: case T_MULT: case T_DIV:
            if (eh_numerico(ta) && eh_numerico(tb))
                r = (ta == TIPO_REAL || tb == TIPO_REAL) ? TIPO_REAL : TIPO_INTEIRO;
            else erro_operandos(n, ta, tb);
            break;
        case T_MOD:
            if (ta == TIPO_INTEIRO && tb == TIPO_INTEIRO) r = TIPO_INTEIRO;
            else erro_operandos(n, ta, tb);
            break;
        case T_IGUAL: case T_DIF:
            if ((eh_numerico(ta) && eh_numerico(tb)) || ta == tb) r = TIPO_LOGICO;
            else erro_operandos(n, ta, tb);
            break;
        case T_MENOR: case T_MENOR_IG: case T_MAIOR: case T_MAIOR_IG:
            if ((eh_numerico(ta) && eh_numerico(tb)) ||
                (ta == TIPO_TEXTO && tb == TIPO_TEXTO)) r = TIPO_LOGICO;
            else erro_operandos(n, ta, tb);
            break;
        case T_E: case T_OU:
            if (ta == TIPO_LOGICO && tb == TIPO_LOGICO) r = TIPO_LOGICO;
            else erro_operandos(n, ta, tb);
            break;
        default: break;
        }
        break;

    default: break;
    }

    n->tipo_expr = r;   /* anota o tipo na AST (usado pelo interpretador) */
    return r;
}

/* ------------------------------------------------------------------ */
/* REGRA 3: compatibilidade de tipos na atribuicao                     */
/*   destino = origem          -> ok                                   */
/*   real    = inteiro         -> ok (conversao automatica)            */
/*   qualquer outro caso       -> erro                                 */
/* ------------------------------------------------------------------ */
static int atribuicao_compativel(TipoDado destino, TipoDado origem) {
    return destino == origem || (destino == TIPO_REAL && origem == TIPO_INTEIRO);
}

/* REGRA 5: condicoes devem ser logicas */
static void verificar_condicao(No *cond, const char *comando) {
    TipoDado t = tipo_expr(cond);
    if (t != TIPO_ERRO && t != TIPO_LOGICO) {
        char msg[256];
        sprintf(msg, "a condição do '%s' deve ser do tipo logico, mas é %s",
                comando, nome_tipo(t));
        erro_sem(cond->linha, msg);
    }
}

static void verificar_comandos(No *c);

static void verificar_comando(No *c) {
    char msg[256];
    switch (c->tipo) {
    case N_ATRIB: {
        Simbolo *s = usar(c->nome, c->linha);
        TipoDado t = tipo_expr(c->a);
        if (s && t != TIPO_ERRO && !atribuicao_compativel(s->tipo, t)) {
            sprintf(msg, "tipos incompatíveis na atribuição: '%s' é %s, "
                    "mas a expressão é %s", c->nome, nome_tipo(s->tipo), nome_tipo(t));
            erro_sem(c->linha, msg);
        }
        break;
    }
    case N_LEIA:
        usar(c->nome, c->linha);
        break;
    case N_ESCREVA:
        for (No *e = c->a; e; e = e->prox) tipo_expr(e);  /* qualquer tipo pode ser escrito */
        break;
    case N_SE:
        verificar_condicao(c->a, "se");
        verificar_comandos(c->b);
        verificar_comandos(c->c);
        break;
    case N_ENQUANTO:
        verificar_condicao(c->a, "enquanto");
        verificar_comandos(c->b);
        break;
    default: break;
    }
}

static void verificar_comandos(No *c) {
    for (; c; c = c->prox) verificar_comando(c);
}

int analisar_semantico(No *programa) {
    qtd_simbolos = 0;
    qtd_erros = 0;
    for (No *d = programa->a; d; d = d->prox) declarar(d);
    verificar_comandos(programa->b);
    return qtd_erros;
}
