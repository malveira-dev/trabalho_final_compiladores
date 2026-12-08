/*
 * preproc.h - Passo 1: Pre-processamento do codigo-fonte MiniPort.
 */
#ifndef PREPROC_H
#define PREPROC_H

/*
 * Le o arquivo inteiro para a memoria. Retorna NULL se nao conseguir abrir.
 */
char *ler_arquivo(const char *caminho);

/*
 * Recebe o texto original e devolve um NOVO texto (alocado com malloc):
 *   - comentarios de linha (# ...) e de bloco (/ * ... * /) sao removidos;
 *   - sequencias de espacos/tabs viram um unico espaco;
 *   - espacos no inicio e no fim de cada linha sao removidos;
 *   - o conteudo de strings "..." e preservado exatamente;
 *   - as quebras de linha sao mantidas (para os numeros de linha das
 *     mensagens de erro continuarem corretos).
 * Em caso de erro (comentario de bloco ou string nao fechados) imprime a
 * mensagem e retorna NULL.
 */
char *preprocessar(const char *fonte);

#endif
