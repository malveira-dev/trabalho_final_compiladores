/*
 * main.c - Ponto de entrada do interpretador MiniPort.
 *
 * Encadeia as fases, como um compilador de verdade:
 *
 *   arquivo .mp
 *     -> [1] pre-processamento   (preproc.c)   texto limpo
 *     -> [2] analise lexica      (lexer.c)     lista de tokens
 *     -> [3] analise sintatica   (parser.c)    AST
 *     -> [4] analise semantica   (semantic.c)  AST com tipos verificados
 *     -> [5] execucao            (interp.c)    resultado do programa
 *
 * Se uma fase falha, as seguintes nao sao executadas.
 *
 * Codigos de saida (usados pelo script de testes):
 *   0 = sucesso   1 = uso/arquivo   2 = pre-proc./lexico
 *   3 = sintatico 4 = semantico     5 = execucao
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "preproc.h"
#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "interp.h"

#ifdef _WIN32
#include <windows.h>
#endif

static void uso(const char *prog) {
    printf("Uso: %s <arquivo.mp> [opções]\n\n", prog);
    printf("Opções:\n");
    printf("  --pre      mostra o código após o pré-processamento\n");
    printf("  --tokens   mostra a lista de tokens reconhecidos\n");
    printf("  --ast      mostra a árvore sintática (AST)\n");
    printf("  --tudo     mostra tudo acima\n");
    printf("  --validar  apenas valida (não executa o programa)\n");
}

static void titulo(const char *t) {
    printf("\n==================== %s ====================\n", t);
}

int main(int argc, char **argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   /* acentos corretos no terminal do Windows */
#endif
    /* sem buffer: mensagens de erro (stderr) e saida normal (stdout)
     * aparecem na ordem certa, mesmo redirecionadas */
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);

    const char *arquivo = NULL;
    int ver_pre = 0, ver_tokens = 0, ver_ast = 0, so_validar = 0;

    for (int i = 1; i < argc; i++) {
        if      (strcmp(argv[i], "--pre") == 0)     ver_pre = 1;
        else if (strcmp(argv[i], "--tokens") == 0)  ver_tokens = 1;
        else if (strcmp(argv[i], "--ast") == 0)     ver_ast = 1;
        else if (strcmp(argv[i], "--tudo") == 0)    ver_pre = ver_tokens = ver_ast = 1;
        else if (strcmp(argv[i], "--validar") == 0) so_validar = 1;
        else if (argv[i][0] == '-') { uso(argv[0]); return 1; }
        else arquivo = argv[i];
    }
    if (!arquivo) { uso(argv[0]); return 1; }

    /* Leitura do arquivo-fonte */
    char *fonte = ler_arquivo(arquivo);
    if (!fonte) {
        fprintf(stderr, "Erro: não foi possível abrir o arquivo '%s'\n", arquivo);
        return 1;
    }
    printf("MiniPort - analisando '%s'\n", arquivo);

    /* [1] Pre-processamento */
    char *limpo = preprocessar(fonte);
    if (!limpo) { printf("[1/4] Pré-processamento ... FALHOU\n"); return 2; }
    printf("[1/4] Pré-processamento ... OK\n");
    if (ver_pre) {
        titulo("CÓDIGO PRÉ-PROCESSADO");
        int ln = 1;
        printf("%3d | ", ln);
        for (const char *p = limpo; *p; p++) {
            putchar(*p);
            if (*p == '\n' && p[1]) printf("%3d | ", ++ln);
        }
        printf("\n");
    }

    /* [2] Analise lexica */
    int erros_lex = 0;
    ListaTokens tokens = analisar_lexico(limpo, &erros_lex);
    if (erros_lex > 0) {
        printf("[2/4] Análise léxica ...... FALHOU (%d erro(s) léxico(s))\n", erros_lex);
        return 2;
    }
    printf("[2/4] Análise léxica ...... OK (%d tokens)\n", tokens.qtd);
    if (ver_tokens) {
        titulo("TOKENS");
        imprimir_tokens(&tokens);
    }

    /* [3] Analise sintatica */
    No *ast = analisar_sintatico(&tokens);
    if (!ast) { printf("[3/4] Análise sintática ... FALHOU\n"); return 3; }
    printf("[3/4] Análise sintática ... OK\n");
    if (ver_ast) {
        titulo("ÁRVORE SINTÁTICA (AST)");
        imprimir_ast(ast);
    }

    /* [4] Analise semantica */
    int erros_sem = analisar_semantico(ast);
    if (erros_sem > 0) {
        printf("[4/4] Análise semântica ... FALHOU (%d erro(s) semântico(s))\n", erros_sem);
        return 4;
    }
    printf("[4/4] Análise semântica ... OK\n");

    if (so_validar) {
        printf("\nPrograma válido.\n");
        return 0;
    }

    /* [5] Execucao */
    titulo("EXECUÇÃO");
    int r = executar(ast);
    printf("==================== FIM (%s) ====================\n",
           r == 0 ? "sucesso" : "erro de execução");
    return r == 0 ? 0 : 5;
}
