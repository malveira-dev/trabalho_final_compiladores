# Tokens da MiniPort

O analisador léxico ([src/lexer.c](../src/lexer.c)) lê o texto já pré-processado e o transforma em uma
sequência de tokens. Cada token guarda o **tipo**, o **lexema** (o texto exato) e a **linha** onde aparece.
Para ver a lista de um programa, use `miniport.exe arquivo.mp --tokens`.

## Palavras reservadas

O lexer primeiro lê o identificador inteiro e depois consulta a tabela `RESERVADAS[]`. Se a palavra estiver
na tabela, vira o token correspondente; se não estiver, vira `T_ID`.

| Lexema | Token | | Lexema | Token |
|---|---|---|---|---|
| `programa` | T_PROGRAMA | | `se` | T_SE |
| `inicio` | T_INICIO | | `entao` | T_ENTAO |
| `fim` | T_FIM | | `senao` | T_SENAO |
| `inteiro` | T_INTEIRO | | `fimse` | T_FIMSE |
| `real` | T_REAL | | `enquanto` | T_ENQUANTO |
| `texto` | T_TEXTO | | `faca` | T_FACA |
| `logico` | T_LOGICO | | `fimenquanto` | T_FIMENQUANTO |
| `leia` | T_LEIA | | `e` / `ou` / `nao` | T_E / T_OU / T_NAO |
| `escreva` | T_ESCREVA | | `verdadeiro` / `falso` | T_VERDADEIRO / T_FALSO |

## Identificadores e literais

| Token | Padrão (expressão regular) | Exemplos |
|---|---|---|
| T_ID | `[A-Za-z_][A-Za-z0-9_]*` (que não seja palavra reservada) | `x`, `media`, `total_2` |
| T_NUM_INT | `[0-9]+` | `0`, `42` |
| T_NUM_REAL | `[0-9]+\.[0-9]+` | `3.14`, `7.5` |
| T_STRING | `"[^"\n]*"` (o lexema guardado não inclui as aspas) | `"olá"` |

## Operadores

| Lexema | Token | Lexema | Token |
|---|---|---|---|
| `:=` | T_ATRIB | `=` | T_IGUAL |
| `+` | T_MAIS | `<>` | T_DIF |
| `-` | T_MENOS | `<` | T_MENOR |
| `*` | T_MULT | `<=` | T_MENOR_IG |
| `/` | T_DIV | `>` | T_MAIOR |
| `%` | T_MOD | `>=` | T_MAIOR_IG |

Os operadores de dois caracteres (`:=`, `<=`, `>=`, `<>`) são testados antes dos de um caractere. Por isso
`<=` vira um único token, e não `<` seguido de `=`.

## Delimitadores

| Lexema | Token | Uso |
|---|---|---|
| `;` | T_PV | fim de declaração ou comando |
| `,` | T_VIRG | separa variáveis e argumentos |
| `(` `)` | T_ABRE_PAR / T_FECHA_PAR | agrupamento, `leia(...)` e `escreva(...)` |
| `.` | T_PONTO | ponto final de `fim.` |
| (fim do texto) | T_EOF | marca o fim da entrada para o parser |

## Erros léxicos detectados

| Situação | Exemplo | Mensagem |
|---|---|---|
| Caractere fora do alfabeto | `x := 10 @ 2;` | `Erro léxico [linha 6]: símbolo inválido '@'` |
| Letra acentuada fora de string | `real preço;` | `símbolo inválido 'ç'` |
| Número colado em letras | `x := 12abc;` | `número malformado '12abc'` |
| `:` sem `=` | `x : 5;` | `símbolo inválido ':' (você quis dizer ':=' ?)` |

O lexer não para no primeiro erro: ele pula o símbolo inválido, continua a leitura e relata **todos** os
erros. Se houver algum, a análise sintática não é executada.

## Exemplo de transformação

Entrada:
```
x := x + 1;
```
Saída (`--tokens`):
```
LINHA  TOKEN           CATEGORIA           LEXEMA
5      T_ID            identificador       x
5      T_ATRIB         operador            :=
5      T_ID            identificador       x
5      T_MAIS          operador            +
5      T_NUM_INT       número              1
5      T_PV            delimitador         ;
```
