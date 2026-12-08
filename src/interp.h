/*
 * interp.h - Resultado final: interpretador da AST.
 */
#ifndef INTERP_H
#define INTERP_H

#include "ast.h"

/* Executa o programa (ja validado). Retorna 0 em sucesso, 1 em erro de execucao. */
int executar(No *programa);

#endif
