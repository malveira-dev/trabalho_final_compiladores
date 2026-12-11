/*
 * interp.c - Resultado final: interpretador.
 *
 * Percorre a AST (ja validada pelo semantico) e executa cada comando.
 * Como o semantico anotou o tipo de cada expressao (tipo_expr), aqui
 * sabemos sempre se uma operacao e inteira, real, de texto ou logica.
 *
 * Erros que so podem ser detectados em tempo de execucao:
 *   - divisao (ou resto) por zero;
 *   - valor digitado no 'leia' incompativel com o tipo da variavel.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include "interp.h"

/* Valor em tempo de execucao ("uniao etiquetada"). */
typedef struct {
    TipoDado tipo;
    long i;        /* inteiro e logico (0/1) */
    double r;      /* real                   */
    char *s;       /* texto                  */
} Valor;

typedef struct {
    const char *nome;
    Valor valor;
} Variavel;

#define MAX_VARS 256
static Variavel memoria[MAX_VARS];
static int qtd_vars;
static jmp_buf erro_execucao;

static void erro_exec(int linha, const char *msg, const char *extra) {
    fflush(stdout);
    fprintf(stderr, "\nErro de execução [linha %d]: %s%s\n", linha, msg, extra ? extra : "");
    longjmp(erro_execucao, 1);
}

static char *dup(const char *s) {
    char *r = malloc(strlen(s) + 1);
    strcpy(r, s);
    return r;
}

static Variavel *variavel(const char *nome) {
    for (int k = 0; k < qtd_vars; k++)
        if (strcmp(memoria[k].nome, nome) == 0) return &memoria[k];
    return NULL;  /* nao acontece: o semantico ja garantiu a declaracao */
}

/* Converte inteiro -> real quando necessario. */
static double como_real(Valor v) { return v.tipo == TIPO_REAL ? v.r : (double)v.i; }

static Valor v_int(long i)    { Valor v = {TIPO_INTEIRO, i, 0, NULL}; return v; }
static Valor v_real(double r) { Valor v = {TIPO_REAL, 0, r, NULL};    return v; }
static Valor v_log(int b)     { Valor v = {TIPO_LOGICO, b ? 1 : 0, 0, NULL}; return v; }
static Valor v_txt(char *s)   { Valor v = {TIPO_TEXTO, 0, 0, s};      return v; }

/* ------------------------------------------------------------------ */
/* Avaliacao de expressoes                                             */
/* ------------------------------------------------------------------ */
static Valor avaliar(No *n);

/* Compara dois valores: <0, 0 ou >0 (numeros, textos ou logicos). */
static int comparar(Valor a, Valor b) {
    if (a.tipo == TIPO_TEXTO) return strcmp(a.s, b.s);
    if (a.tipo == TIPO_LOGICO) return (int)(a.i - b.i);
    double x = como_real(a), y = como_real(b);
    return (x > y) - (x < y);
}

static Valor avaliar_binario(No *n) {
    /* curto-circuito para 'e' / 'ou' */
    if (n->op == T_E) {
        if (!avaliar(n->a).i) return v_log(0);
        return v_log(avaliar(n->b).i);
    }
    if (n->op == T_OU) {
        if (avaliar(n->a).i) return v_log(1);
        return v_log(avaliar(n->b).i);
    }

    Valor a = avaliar(n->a);
    Valor b = avaliar(n->b);

    switch (n->op) {
    case T_MAIS:
        if (n->tipo_expr == TIPO_TEXTO) {            /* concatenacao */
            char *s = malloc(strlen(a.s) + strlen(b.s) + 1);
            strcpy(s, a.s);
            strcat(s, b.s);
            return v_txt(s);
        }
        /* fallthrough */
    case T_MENOS:
    case T_MULT:
    case T_DIV:
        if (n->op == T_DIV && como_real(b) == 0.0)
            erro_exec(n->linha, "divisão por zero", NULL);
        if (n->tipo_expr == TIPO_REAL) {
            double x = como_real(a), y = como_real(b);
            switch (n->op) {
                case T_MAIS:  return v_real(x + y);
                case T_MENOS: return v_real(x - y);
                case T_MULT:  return v_real(x * y);
                default:      return v_real(x / y);
            }
        } else {
            switch (n->op) {
                case T_MAIS:  return v_int(a.i + b.i);
                case T_MENOS: return v_int(a.i - b.i);
                case T_MULT:  return v_int(a.i * b.i);
                default:      return v_int(a.i / b.i);   /* divisao inteira */
            }
        }
    case T_MOD:
        if (b.i == 0) erro_exec(n->linha, "resto de divisão por zero", NULL);
        return v_int(a.i % b.i);
    case T_IGUAL:    return v_log(comparar(a, b) == 0);
    case T_DIF:      return v_log(comparar(a, b) != 0);
    case T_MENOR:    return v_log(comparar(a, b) < 0);
    case T_MENOR_IG: return v_log(comparar(a, b) <= 0);
    case T_MAIOR:    return v_log(comparar(a, b) > 0);
    case T_MAIOR_IG: return v_log(comparar(a, b) >= 0);
    default:         return v_int(0);
    }
}

static Valor avaliar(No *n) {
    switch (n->tipo) {
    case N_NUM_INT:  return v_int(n->ival);
    case N_NUM_REAL: return v_real(n->rval);
    case N_STRING:   return v_txt(n->sval);
    case N_LOGICO:   return v_log((int)n->ival);
    case N_VAR:      return variavel(n->nome)->valor;
    case N_UNARIO: {
        Valor a = avaliar(n->a);
        if (n->op == T_NAO) return v_log(!a.i);
        return a.tipo == TIPO_REAL ? v_real(-a.r) : v_int(-a.i);
    }
    case N_BINARIO:  return avaliar_binario(n);
    default:         return v_int(0);
    }
}

/* ------------------------------------------------------------------ */
/* Saida e entrada                                                     */
/* ------------------------------------------------------------------ */
static void escrever_valor(Valor v) {
    char buf[64];
    switch (v.tipo) {
    case TIPO_INTEIRO: printf("%ld", v.i); break;
    case TIPO_LOGICO:  printf("%s", v.i ? "verdadeiro" : "falso"); break;
    case TIPO_TEXTO:   printf("%s", v.s); break;
    case TIPO_REAL:
        sprintf(buf, "%.6g", v.r);
        /* garante que um real sempre apareca com parte decimal (10 -> 10.0) */
        if (!strchr(buf, '.') && !strchr(buf, 'e') && !strchr(buf, 'n') && !strchr(buf, 'i'))
            strcat(buf, ".0");
        printf("%s", buf);
        break;
    default: break;
    }
}

static void ler_variavel(No *c) {
    Variavel *var = variavel(c->nome);
    char linha[1024];
    char *fim;

    fflush(stdout);
    if (!fgets(linha, sizeof linha, stdin))
        erro_exec(c->linha, "não há mais dados de entrada para leia de ", c->nome);
    linha[strcspn(linha, "\r\n")] = '\0';

    /* remove o BOM UTF-8 que o PowerShell coloca na entrada redirecionada */
    if ((unsigned char)linha[0] == 0xEF && (unsigned char)linha[1] == 0xBB &&
        (unsigned char)linha[2] == 0xBF)
        memmove(linha, linha + 3, strlen(linha + 3) + 1);

    /* para numeros e logicos, ignora espacos nas pontas ("  5 " -> "5") */
    if (var->valor.tipo != TIPO_TEXTO) {
        size_t n = strlen(linha);
        while (n > 0 && (linha[n - 1] == ' ' || linha[n - 1] == '\t')) linha[--n] = '\0';
        size_t ini = strspn(linha, " \t");
        if (ini > 0) memmove(linha, linha + ini, strlen(linha + ini) + 1);
    }

    switch (var->valor.tipo) {
    case TIPO_INTEIRO: {
        long x = strtol(linha, &fim, 10);
        if (fim == linha || *fim != '\0')
            erro_exec(c->linha, "valor digitado não é um inteiro: ", linha);
        var->valor.i = x;
        break;
    }
    case TIPO_REAL: {
        double x = strtod(linha, &fim);
        if (fim == linha || *fim != '\0')
            erro_exec(c->linha, "valor digitado não é um real: ", linha);
        var->valor.r = x;
        break;
    }
    case TIPO_LOGICO:
        if (strcmp(linha, "verdadeiro") == 0) var->valor.i = 1;
        else if (strcmp(linha, "falso") == 0) var->valor.i = 0;
        else erro_exec(c->linha, "valor digitado não é 'verdadeiro' nem 'falso': ", linha);
        break;
    case TIPO_TEXTO:
        var->valor.s = dup(linha);
        break;
    default: break;
    }
}

/* ------------------------------------------------------------------ */
/* Execucao de comandos                                                */
/* ------------------------------------------------------------------ */
static void executar_comandos(No *c);

static void executar_comando(No *c) {
    switch (c->tipo) {
    case N_ATRIB: {
        Variavel *var = variavel(c->nome);
        Valor v = avaliar(c->a);
        if (var->valor.tipo == TIPO_REAL && v.tipo == TIPO_INTEIRO)
            v = v_real((double)v.i);           /* conversao inteiro -> real */
        var->valor = v;
        break;
    }
    case N_LEIA:
        ler_variavel(c);
        break;
    case N_ESCREVA:
        for (No *e = c->a; e; e = e->prox) escrever_valor(avaliar(e));
        printf("\n");
        break;
    case N_SE:
        if (avaliar(c->a).i) executar_comandos(c->b);
        else                 executar_comandos(c->c);
        break;
    case N_ENQUANTO:
        while (avaliar(c->a).i) executar_comandos(c->b);
        break;
    default: break;
    }
}

static void executar_comandos(No *c) {
    for (; c; c = c->prox) executar_comando(c);
}

int executar(No *programa) {
    /* cria as variaveis com valores iniciais padrao */
    qtd_vars = 0;
    for (No *d = programa->a; d; d = d->prox) {
        Variavel *v = &memoria[qtd_vars++];
        v->nome = d->nome;
        v->valor.tipo = d->tipo_decl;
        v->valor.i = 0;
        v->valor.r = 0.0;
        v->valor.s = "";
    }

    if (setjmp(erro_execucao) != 0)
        return 1;
    executar_comandos(programa->b);
    fflush(stdout);
    return 0;
}
