# Análise semântica da MiniPort

Implementação: [src/semantic.c](../src/semantic.c).

## Erro sintático x erro semântico

- O **analisador sintático** confere a **forma**: se a sequência de tokens segue as regras da gramática. Ele
  não sabe o que cada nome significa.
- O **analisador semântico** confere o **significado**: se um programa bem formado faz sentido. Por exemplo,
  se as variáveis existem e se os tipos combinam.

Exemplo:

```
programa erro;
inteiro idade;
inicio
    idade := "vinte";
fim.
```

A linha `idade := "vinte";` segue exatamente a produção `atrib -> ID ':=' expr ';'`, então o parser aceita o
programa. Mas guardar um texto numa variável `inteiro` não faz sentido, e quem rejeita é o semântico:

```
[3/4] Análise sintática ... OK
Erro semântico [linha 4]: tipos incompatíveis na atribuição: 'idade' é inteiro, mas a expressão é texto
[4/4] Análise semântica ... FALHOU (1 erro(s) semântico(s))
```

Já `idade = "vinte";` (com `=` no lugar de `:=`) é **erro sintático**: a forma está errada, e o parser nem
chega a construir a AST.

## Estruturas usadas

- **Tabela de símbolos**: um vetor de `{nome, tipo, linha da declaração}`. É preenchida com as declarações e
  consultada a cada uso de variável.
- **Tipagem das expressões**: a função `tipo_expr()` percorre a AST das folhas para a raiz e calcula o tipo
  de cada nó. Ela anota o tipo no campo `tipo_expr`, que o interpretador usa depois.
- **TIPO_ERRO**: quando um operando já deu erro, a expressão que o contém não gera uma segunda mensagem.
  Isso evita erros em cascata.
- O semântico **não para no primeiro erro**: ele relata todos.

## Regras implementadas

### Regra 1: declaração duplicada
Uma variável não pode ser declarada duas vezes. A função é `declarar()`.
```
inteiro x, y;
real x;            -> Erro semântico [linha 4]: variável 'x' já foi declarada na linha 3
```

### Regra 2: variável não declarada
Toda variável usada em atribuição, expressão ou `leia` precisa estar na tabela de símbolos. A função é
`usar()`.
```
total := x + z;    -> variável 'total' não foi declarada
                   -> variável 'z' não foi declarada
```

### Regra 3: compatibilidade de tipos na atribuição
A função é `atribuicao_compativel()`.

| Destino \ Expressão | inteiro | real | texto | logico |
|---|---|---|---|---|
| **inteiro** | ok | erro | erro | erro |
| **real** | ok (converte) | ok | erro | erro |
| **texto** | erro | erro | ok | erro |
| **logico** | erro | erro | erro | ok |

`inteiro -> real` é permitido porque não perde informação. `real -> inteiro` perderia a parte decimal, então
é proibido.

### Regra 4: compatibilidade dos operandos
A função é `tipo_expr()`.

| Operador | Operandos aceitos | Tipo do resultado |
|---|---|---|
| `+` | números, ou texto + texto | real se algum for real; senão inteiro; texto (concatenação) |
| `-` `*` `/` | números | real se algum for real; senão inteiro |
| `%` | inteiro e inteiro | inteiro |
| `=` `<>` | dois números, ou dois valores do mesmo tipo | logico |
| `<` `<=` `>` `>=` | dois números, ou dois textos | logico |
| `e` `ou` | logico e logico | logico |
| `nao` | logico | logico |
| `-` unário | número | o mesmo tipo |

```
x := nome * 2;           -> operador '*' não pode ser usado entre texto e inteiro
ok := verdadeiro + 1;    -> operador '+' não pode ser usado entre logico e inteiro
```

### Regra 5: condição lógica
A condição de `se` e de `enquanto` precisa ser do tipo `logico`. A função é `verificar_condicao()`.
```
se x entao ...           -> a condição do 'se' deve ser do tipo logico, mas é inteiro
```

## Erros que só aparecem na execução

Alguns erros não podem ser detectados antes de rodar, porque dependem de valores. O interpretador trata dois:
- **divisão ou resto por zero**: o valor do divisor só é conhecido durante a execução
  (ver `exemplos/invalidos/execucao_divisao_zero.mp`);
- **entrada inválida** no `leia`: digitar `abc` para uma variável `inteiro`.

## Arquivos de demonstração

Todos estes arquivos estão em `exemplos/invalidos/`. São sintaticamente válidos e rejeitados só pelo
semântico:

- `semantico_nao_declarada.mp`
- `semantico_duplicada.mp`
- `semantico_tipo_atribuicao.mp`
- `semantico_operandos.mp`
- `semantico_condicao.mp`
