# MiniPort: uma pequena linguagem interpretada, escrita em C

Trabalho Final de Compiladores (PUC Goiás).

**Alunos:** Gabriel Alves e Iago Malveira

**Data:** 11/12/2026

**Vídeo (Teams, com transcrição):** https://teams.microsoft.com/l/meetingrecap?driveId=b%21hofK9M5wc0-qFlyctoPFZTvSkt2mdZVJg533vfVaP-sZOViDu6M3TbWfaJcy30YJ&driveItemId=01FLT664X5QGMEWOMKENBY33LEWZY7ZOI3&sitePath=https%3A%2F%2Fpucdegoias-my.sharepoint.com%2F%3Av%3A%2Fg%2Fpersonal%2F20231002800235_pucgo_edu_br%2FIQD9gZhLOYojQ43tZLZx_LkbAZQzqLoBusrBAbM2FRPAobk&fileUrl=https%3A%2F%2Fpucdegoias-my.sharepoint.com%2F%3Av%3A%2Fg%2Fpersonal%2F20231002800235_pucgo_edu_br%2FIQD9gZhLOYojQ43tZLZx_LkbAZQzqLoBusrBAbM2FRPAobk&threadId=19%3A6cef5fa8-25ed-4301-9e02-940f1407c7a7_72e2226c-9286-40e7-9611-9db91567f225%40unq.gbl.spaces&callId=18ffefd7-03a9-41aa-ac11-a2b6c4c53781&threadType=OneOnOneChat&meetingType=Unknown&subType=RecapSharingLink_RecapChiclet&recapType=RecordingAndTranscript

## 1. Finalidade da linguagem

A **MiniPort** é uma linguagem imperativa e didática, com palavras-chave em português, para escrever pequenos
cálculos e algoritmos com entrada e saída: média de notas, fatorial, tabuada, números primos etc.

O projeto é um **interpretador**. O código-fonte passa pelas mesmas fases de um compilador e, se não houver
erros, é executado:

```
arquivo .mp
  -> [1] Pré-processamento  (src/preproc.c)   remove comentários e espaços desnecessários
  -> [2] Análise léxica     (src/lexer.c)     gera a lista de tokens
  -> [3] Análise sintática  (src/parser.c)    confere a gramática e monta a AST
  -> [4] Análise semântica  (src/semantic.c)  declarações e tipos
  -> [5] Execução           (src/interp.c)    interpreta a AST
```

Quando uma fase encontra erro, as fases seguintes não rodam.

## 2. A linguagem em um exemplo

```
# comentário de linha
/* comentário
   de bloco */
programa fatorial;
inteiro n, i, fat;
inicio
    escreva("Digite um número inteiro:");
    leia(n);
    fat := 1;
    i := 1;
    enquanto i <= n faca
        fat := fat * i;
        i := i + 1;
    fimenquanto
    escreva(n, "! = ", fat);
fim.
```

### Comandos e regras básicas

| Construção | Forma |
|---|---|
| Estrutura | `programa nome;` + declarações + `inicio` ... `fim.` |
| Declaração | `inteiro a, b;` `real x;` `texto s;` `logico ok;` (sempre antes do `inicio`) |
| Atribuição | `variavel := expressão;` |
| Entrada | `leia(variavel);` (lê uma linha e converte para o tipo da variável) |
| Saída | `escreva(expr1, expr2, ...);` (escreve tudo na mesma linha e pula de linha no final) |
| Condição | `se cond entao ... [senao ...] fimse` |
| Repetição | `enquanto cond faca ... fimenquanto` |
| Aritméticos | `+ - * / %` (`+` também concatena textos; `/` entre inteiros é divisão inteira) |
| Relacionais | `= <> < <= > >=` |
| Lógicos | `e ou nao`, literais `verdadeiro` e `falso` |
| Comentários | `# até o fim da linha` e `/* bloco */` |

Outras regras:
- Identificadores começam com letra ou `_` e continuam com letras, dígitos ou `_`. Não podem ter acento.
- Diferença entre maiúsculas e minúsculas: `X` e `x` são variáveis diferentes.
- Strings ficam entre aspas duplas e não podem atravessar linhas.
- As variáveis começam com valor padrão: `0`, `0.0`, `""` ou `falso`.

## 3. Como compilar e executar

É preciso ter o `gcc` instalado (MinGW no Windows).

```bat
build.bat                       :: ou: make
miniport.exe exemplos\validos\01_ola.mp
```

Opções para ver cada fase:

| Opção | Mostra |
|---|---|
| `--pre` | o código depois do pré-processamento, com os números de linha |
| `--tokens` | a tabela de tokens (linha, token, categoria, lexema) |
| `--ast` | a árvore sintática |
| `--tudo` | todas as anteriores |
| `--validar` | só analisa, sem executar |

Para programas com `leia`, digite a entrada ou redirecione um arquivo:

```bat
miniport.exe exemplos\validos\02_fatorial.mp < exemplos\validos\02_fatorial.in
```

**Códigos de saída:** 0 = sucesso, 1 = arquivo/uso, 2 = pré-processamento ou léxico, 3 = sintático,
4 = semântico, 5 = execução.

## 4. Testes realizados

Para rodar todos os testes, use `testar.bat` (Windows) ou `sh testar.sh` (Linux/Git Bash). Com `-v`, os
scripts mostram também a saída de cada programa. Cada arquivo tem que terminar na fase indicada pelo nome:

| Arquivo | Resultado esperado | Mensagem obtida |
|---|---|---|
| `validos/01_ola.mp` | executa | `Olá, mundo! Esta é a linguagem MiniPort.` |
| `validos/02_fatorial.mp` (entrada 5) | executa | `5! = 120` |
| `validos/03_media.mp` | executa | `Média: 6.91667` / `Situação: aprovado` |
| `validos/04_logica.mp` | executa | uso de `logico`, `e/ou/nao`, `%`, concatenação e precedência |
| `validos/05_tabuada.mp` | executa | laços aninhados |
| `validos/06_primos.mp` (entrada 30) | executa | `Total de primos: 10` |
| `invalidos/preproc_comentario_aberto.mp` | pré-proc. | `comentário de bloco '/*' aberto e nunca fechado` |
| `invalidos/preproc_string_aberta.mp` | pré-proc. | `string não fechada` |
| `invalidos/lexico_simbolo_invalido.mp` | léxico | `símbolo inválido '@'` e `símbolo inválido '$'` |
| `invalidos/lexico_acento.mp` | léxico | `símbolo inválido 'ç'` |
| `invalidos/lexico_numero_malformado.mp` | léxico | `número malformado '12abc'` |
| `invalidos/lexico_atribuicao.mp` | léxico | `símbolo inválido ':' (você quis dizer ':=' ?)` |
| `invalidos/sintatico_falta_pv.mp` | sintático | `esperado ';' depois de '10', mas foi encontrado 'y'` |
| `invalidos/sintatico_sem_fimse.mp` | sintático | `esperado um comando, 'senao' ou 'fimse', mas foi encontrado 'fim'` |
| `invalidos/sintatico_expressao.mp` | sintático | `esperado uma expressão ..., mas foi encontrado ';'` |
| `invalidos/sintatico_igual.mp` | sintático | `esperado ':=', mas foi encontrado '='` |
| `invalidos/sintatico_sem_ponto.mp` | sintático | `esperado '.' depois de 'fim'` |
| `invalidos/semantico_nao_declarada.mp` | semântico | `variável 'total' não foi declarada` |
| `invalidos/semantico_duplicada.mp` | semântico | `variável 'x' já foi declarada na linha 3` |
| `invalidos/semantico_tipo_atribuicao.mp` | semântico | `'idade' é inteiro, mas a expressão é texto` |
| `invalidos/semantico_operandos.mp` | semântico | `operador '*' não pode ser usado entre texto e inteiro` |
| `invalidos/semantico_condicao.mp` | semântico | `a condição do 'se' deve ser do tipo logico, mas é inteiro` |
| `invalidos/execucao_divisao_zero.mp` | execução | `Erro de execução [linha 10]: divisão por zero` |

Resultado atual: **23 testes OK, 0 falhas.**

## 5. Documentação complementar

- [docs/TOKENS.md](docs/TOKENS.md): lista dos tokens reconhecidos
- [docs/GRAMATICA.md](docs/GRAMATICA.md): a gramática livre de contexto e como o parser a implementa
- [docs/SEMANTICA.md](docs/SEMANTICA.md): as regras semânticas e a diferença entre erro sintático e semântico

## 6. Estrutura do projeto

```
src/main.c        encadeia as fases e trata as opções da linha de comando
src/preproc.c/h   Passo 1: pré-processamento (máquina de estados)
src/lexer.c/h     Passo 2: analisador léxico (autômato escrito à mão)
src/ast.c/h       árvore sintática abstrata e sua impressão
src/parser.c/h    Passo 3A: analisador sintático descendente recursivo
src/semantic.c/h  Passo 3B: tabela de símbolos e verificação de tipos
src/interp.c/h    resultado final: interpretador
exemplos/         programas válidos (.mp + entradas .in) e inválidos
docs/             tokens, gramática, semântica e roteiro do vídeo
```
