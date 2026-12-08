/*
 * parser.h - Passo 3 (Parte A): Analisador sintatico descendente recursivo.
 */
#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "ast.h"

/*
 * Verifica se a sequencia de tokens segue a gramatica da MiniPort e
 * constroi a AST. Retorna NULL (apos imprimir a mensagem) no primeiro
 * erro sintatico encontrado.
 */
No *analisar_sintatico(const ListaTokens *tokens);

#endif
