/*
 * semantic.h - Passo 3 (Parte B): Analisador semantico.
 */
#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"

/*
 * Percorre a AST verificando:
 *   1. declaracao duplicada;
 *   2. uso de variavel nao declarada;
 *   3. compatibilidade de tipos na atribuicao;
 *   4. compatibilidade dos operandos nas operacoes;
 *   5. condicao de 'se'/'enquanto' deve ser logica.
 * Imprime todos os erros encontrados e retorna a quantidade.
 */
int analisar_semantico(No *programa);

#endif
