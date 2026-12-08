# Gramática da MiniPort (GLC)

## Produções

Notação EBNF: `{ X }` significa zero ou mais repetições de X, e `[ X ]` significa que X é opcional. Os
terminais aparecem entre aspas ou em MAIÚSCULAS (são os tokens de [TOKENS.md](TOKENS.md)).

```
programa  -> 'programa' ID ';' decls 'inicio' cmds 'fim' '.'

decls     -> { decl }
decl      -> tipo ID { ',' ID } ';'
tipo      -> 'inteiro' | 'real' | 'texto' | 'logico'

cmds      -> { cmd }
cmd       -> atrib | leitura | escrita | se | enquanto
atrib     -> ID ':=' expr ';'
leitura   -> 'leia' '(' ID ')' ';'
escrita   -> 'escreva' '(' expr { ',' expr } ')' ';'
se        -> 'se' expr 'entao' cmds [ 'senao' cmds ] 'fimse'
enquanto  -> 'enquanto' expr 'faca' cmds 'fimenquanto'

expr      -> exprE { 'ou' exprE }
exprE     -> exprRel { 'e' exprRel }
exprRel   -> exprAd [ opRel exprAd ]
exprAd    -> termo { ( '+' | '-' ) termo }
termo     -> fator { ( '*' | '/' | '%' ) fator }
fator     -> NUM_INT | NUM_REAL | STRING | 'verdadeiro' | 'falso'
           | ID | '(' expr ')' | '-' fator | 'nao' fator
opRel     -> '=' | '<>' | '<' | '<=' | '>' | '>='
```

### As mesmas produções em BNF pura

Sem repetição e sem opcional, usando ε para a cadeia vazia:

```
decls      -> decl decls | ε
decl       -> tipo ID listaId ';'
listaId    -> ',' ID listaId | ε
cmds       -> cmd cmds | ε
se         -> 'se' expr 'entao' cmds senaoOpc 'fimse'
senaoOpc   -> 'senao' cmds | ε
listaExpr  -> ',' expr listaExpr | ε
expr       -> exprE expr'
expr'      -> 'ou' exprE expr' | ε
exprAd     -> termo exprAd'
exprAd'    -> '+' termo exprAd' | '-' termo exprAd' | ε
termo      -> fator termo'
termo'     -> '*' fator termo' | '/' fator termo' | '%' fator termo' | ε
... (exprE e exprRel seguem o mesmo padrão)
```

## Precedência e associatividade

A precedência está na própria gramática: quanto mais perto de `fator` um operador aparece, mais cedo ele é
agrupado.

| Precedência | Operadores | Não-terminal |
|---|---|---|
| 1 (maior) | `-` unário, `nao`, `( )` | fator |
| 2 | `*` `/` `%` | termo |
| 3 | `+` `-` | exprAd |
| 4 | `=` `<>` `<` `<=` `>` `>=` | exprRel |
| 5 | `e` | exprE |
| 6 (menor) | `ou` | expr |

- Os operadores aritméticos e lógicos são **associativos à esquerda**. As repetições `{ }` viram laços
  `while` no parser, e o laço monta a árvore da esquerda para a direita: `a - b - c` = `(a - b) - c`.
- Os relacionais **não são associativos**: `1 < 2 < 3` é erro sintático (`[ ]` permite um só operador).

Exemplo: `2 + 3 * 4` gera esta AST (veja `--ast`):
```
Op '+'
|   Inteiro 2
|   Op '*'
|   |   Inteiro 3
|   |   Inteiro 4
```

## Método de análise: descendente recursivo (LL(1))

O analisador ([src/parser.c](../src/parser.c)) é **descendente recursivo preditivo**:

1. **Uma função para cada não-terminal**: `programa()`, `decl()`, `cmd()`, `expr()`, `termo()`, `fator()` etc.
2. **Um token de lookahead** (`atual()`). Olhando só esse token, a função sabe qual produção aplicar. Em
   `cmd()`, por exemplo:

   | Token atual | Produção escolhida |
   |---|---|
   | ID | `atrib` |
   | `leia` | `leitura` |
   | `escreva` | `escrita` |
   | `se` | `se` |
   | `enquanto` | `enquanto` |
   | outro | erro sintático |

3. **Terminais** são consumidos por `consumir(T)`. Se o token atual não for o esperado, `consumir` chama
   `erro()`.
4. **Repetições** `{ ... }` são laços `while` que testam o FIRST do elemento repetido. Um exemplo é
   `inicio_de_comando()`, que testa FIRST(cmd).

A gramática é LL(1) porque:
- as alternativas de cada não-terminal começam com terminais diferentes (os conjuntos FIRST são disjuntos);
- não há recursão à esquerda, porque as repetições usam `{ }`;
- o "senão pendurado" não existe, porque todo `se` termina obrigatoriamente com `fimse`.

## Tratamento de erros sintáticos

No primeiro erro, `erro()` mostra a linha, o que era esperado e o que foi encontrado, e interrompe a análise
com `longjmp`.

| Entrada | Mensagem |
|---|---|
| `x := 10` (sem `;`) | `Erro sintático [linha 6]: esperado ';' depois de '10', mas foi encontrado 'y'` |
| `x = 5;` | `esperado ':=', mas foi encontrado '='` |
| `x := 5 + ;` | `esperado uma expressão (número, texto, variável, '(' ...), mas foi encontrado ';'` |
| `se ...` sem `fimse` | `esperado um comando, 'senao' ou 'fimse', mas foi encontrado 'fim'` |
| `fim` sem ponto | `esperado '.' depois de 'fim', mas foi encontrado fim do arquivo` |

Quando falta `;`, `)` ou `.`, a mensagem aponta a linha do token **anterior**. O usuário esqueceu de fechar
a linha de cima, e o token encontrado já está na linha seguinte.
