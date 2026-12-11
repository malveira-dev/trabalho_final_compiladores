# Roteiro da apresentação em dupla (≈ 13 minutos)

O roteiro é dividido em duas partes:

| Parte | Quem | Conteúdo | Tempo |
|---|---|---|---|
| Abertura | **Aluno 1** | Apresentação da dupla e do projeto | 0:30 |
| Parte 1 | **Aluno 1** | Linguagem, pré-processamento e análise léxica | ~5:00 |
| Parte 2 | **Aluno 2** | Gramática, análise sintática e análise semântica | ~5:30 |
| Fechamento | **Aluno 1 → Aluno 2** | Execução, bateria de testes e conclusão | ~2:00 |

Como ler o roteiro:
- **🖥️ FAZER** é o que aparece na tela.
- **🎤 FALAR** é uma sugestão de fala.

> ⚠️ O PDF avisa que **ler um roteiro pronto não garante a nota integral**. Usem as falas como base, mas
> treinem até conseguir dizer a ideia com as próprias palavras. Quem estiver falando deve ser quem estiver
> com o mouse.

---

## 0. Preparação (antes de apertar "Gravar")

1. Abram a pasta `c:\AA FACULDADE\compiladores` no **VS Code**.
2. Aumentem a fonte para a gravação ficar legível (`Ctrl` + `+` duas ou três vezes).
3. Abram um terminal **PowerShell** no VS Code (`Ctrl` + `'`) e rodem:
   ```powershell
   .\build.bat
   cls
   ```
4. Deixem estas abas abertas, nesta ordem:

   | # | Arquivo |
   |---|---|
   | 1 | `exemplos\validos\02_fatorial.mp` |
   | 2 | `src\main.c` |
   | 3 | `src\preproc.c` |
   | 4 | `src\lexer.c` |
   | 5 | `docs\GRAMATICA.md` |
   | 6 | `src\parser.c` |
   | 7 | `exemplos\invalidos\semantico_tipo_atribuicao.mp` |
   | 8 | `src\semantic.c` |
   | 9 | `src\interp.c` |

5. No Teams, iniciem a reunião, **liguem a transcrição**, compartilhem a tela do VS Code e iniciem a
   gravação.
6. No PowerShell, o programa sempre roda com `.\` na frente: `.\miniport.exe arquivo`.
7. Para pular para uma linha no VS Code: `Ctrl` + `G` e o número da linha.

---

## ABERTURA (Aluno 1, ~30 s)

**🖥️ FAZER:** deixar o VS Code aberto no `README.md`.

**🎤 FALAR:**
> "Olá, professor. Eu sou o **[nome do Aluno 1]** e esta é minha dupla, **[nome do Aluno 2]**. Este é o nosso
> trabalho final de Compiladores. A gente criou uma pequena linguagem chamada **MiniPort**, implementada em
> C. O programa funciona como um **interpretador**: pega um código-fonte, passa por todas as fases que a
> gente estudou na disciplina (pré-processamento, análise léxica, sintática e semântica) e, se estiver tudo
> certo, executa o programa. Eu vou apresentar a linguagem, o pré-processamento e o léxico, e o
> [Aluno 2] vai apresentar a gramática, o analisador sintático e o semântico."

---

# PARTE 1: ALUNO 1

## 1.1 A linguagem (~1:30)

**🖥️ FAZER:** abrir `exemplos\validos\02_fatorial.mp`.

**🎤 FALAR:**
> "A MiniPort é uma linguagem **didática**, com palavras-chave em português, feita para pequenos cálculos e
> algoritmos com entrada e saída. Esse aqui é um programa que calcula o fatorial."

**🖥️ FAZER:** passar o mouse em cada parte enquanto explica.

> "Todo programa começa com `programa` e o nome, seguido das **declarações de variáveis**. A linguagem tem
> quatro tipos: `inteiro`, `real`, `texto` e `logico`. Depois vem o bloco entre `inicio` e `fim`, que
> termina com ponto.
>
> Os comandos são poucos:
> - `leia`, para entrada;
> - `escreva`, para saída;
> - a atribuição com `:=`;
> - o `se`, `entao`, `senao`, `fimse` para decisão;
> - o `enquanto`, `faca`, `fimenquanto` para repetição.
>
> A gente também tem dois tipos de comentário: o de linha, com `#`, e o de bloco, com barra-asterisco."

**🖥️ FAZER:** abrir `src\main.c` e mostrar o comentário do topo (linhas 1 a 19).

> "No `main.c` dá pra ver o caminho que o código percorre:
> 1. pré-processamento;
> 2. léxico;
> 3. sintático;
> 4. semântico;
> 5. execução.
>
> Cada fase fica num arquivo separado, e se uma fase encontra erro as seguintes não rodam, igual a um
> compilador de verdade."

## 1.2 Pré-processamento (~1:30)

**🖥️ FAZER:** abrir `src\preproc.c` e mostrar a linha 17, com o `enum` dos estados.

**🎤 FALAR:**
> "O primeiro passo é o **pré-processamento**: ler o arquivo e limpar o texto. A gente implementou isso como
> uma **máquina de estados**. São quatro estados:
> - `NORMAL`, para o código comum;
> - `STRING`, quando está dentro de aspas;
> - `COM_LINHA`, dentro de um comentário de linha;
> - `COM_BLOCO`, dentro de um comentário de bloco."

**🖥️ FAZER:** rolar até o `switch (estado)` e mostrar os `case`.

> "O programa lê caractere por caractere. Quando acha um `#` ou um `/*`, entra no estado de comentário e
> descarta tudo até sair dele. Espaços repetidos viram um só, e os espaços no começo e no fim da linha são
> removidos.
>
> Tem dois cuidados importantes:
> - **Dentro de string nada é alterado.** Se tiver um `#` dentro de aspas, ele não é comentário.
> - **As quebras de linha são mantidas**, mesmo dentro de comentários. Assim, quando uma fase seguinte der
>   erro, o número da linha bate com o arquivo original."

**🖥️ FAZER:** no terminal:
```powershell
.\miniport.exe exemplos\validos\03_media.mp --pre
```
Depois, mostrar lado a lado o arquivo `03_media.mp` original.

> "Aqui está a saída do pré-processador: o comentário de bloco do começo sumiu, mas as linhas continuam
> numeradas igual ao original. O comentário depois do `n2` também saiu."

**🖥️ FAZER:**
```powershell
cls
.\miniport.exe exemplos\invalidos\preproc_comentario_aberto.mp
```
> "E se alguém abre um comentário de bloco e esquece de fechar, o pré-processador já avisa a linha onde ele
> começou."

## 1.3 Analisador léxico (~2:00)

**🖥️ FAZER:** abrir `src\lexer.c`, mostrar o `enum TipoToken` no `lexer.h` (rapidamente) e depois a tabela
`RESERVADAS[]` (linha 27).

**🎤 FALAR:**
> "O segundo passo é o **analisador léxico**. Ele pega o texto limpo e separa em **tokens**. Cada token
> guarda o tipo, o lexema (o texto exato) e a linha. As classes são:
> - palavras reservadas;
> - identificadores;
> - números inteiros e reais;
> - strings;
> - operadores;
> - delimitadores."

**🖥️ FAZER:** `Ctrl+G`, linha **136**: o bloco do identificador.

> "Esse é o coração do léxico, a função `analisar_lexico`. Ela funciona como um **autômato finito**: olha o
> caractere atual e decide qual padrão está começando.
>
> Se começa com letra, ele lê o identificador inteiro e depois consulta a tabela de palavras reservadas. Se
> a palavra estiver lá, como `enquanto`, vira o token da palavra reservada; senão, vira identificador."

**🖥️ FAZER:** linha **145**: os números.

> "Se começa com dígito, é número. Se depois dos dígitos vier um ponto seguido de outro dígito, é um número
> real; senão é inteiro. E se o número estiver colado em letras, tipo `12abc`, é erro léxico."

**🖥️ FAZER:** linha **183**: operadores de dois caracteres.

> "Os operadores de dois caracteres (`:=`, `<=`, `>=`, `<>`) são testados **antes** dos de um caractere.
> Assim o `<=` vira um token só, e não um `<` seguido de `=`."

**🖥️ FAZER:** linha **220**: erro léxico.

> "E se nenhum padrão reconhecer o caractere, é **erro léxico**: símbolo inválido."

**🖥️ FAZER:**
```powershell
cls
.\miniport.exe exemplos\validos\01_ola.mp --tokens
```
> "Aqui está a transformação do código-fonte em sequência de tokens. Para cada token aparecem a linha, o
> tipo, a categoria e o lexema. Por exemplo, o `:=` foi reconhecido como `T_ATRIB`, um operador, e o texto
> entre aspas como `T_STRING`."

**🖥️ FAZER:**
```powershell
cls
.\miniport.exe exemplos\invalidos\lexico_simbolo_invalido.mp
```
> "Agora um erro léxico: esse arquivo tem um `@` e um `$`, que não fazem parte da linguagem. O léxico mostra
> **os dois erros**, porque ele não para no primeiro: pula o símbolo inválido e continua. Como houve erro,
> a análise sintática nem roda."

**🖥️ FAZER (opcional, se tiver tempo):**
```powershell
.\miniport.exe exemplos\invalidos\lexico_acento.mp
```
> "Outro exemplo: identificador com acento, como `preço`, também é inválido, porque o `ç` não pertence ao
> alfabeto dos identificadores."

**🎤 PASSAGEM:**
> "Bom, com os tokens prontos, agora o [Aluno 2] vai mostrar como o analisador sintático verifica se essa
> sequência de tokens segue a gramática."

---

# PARTE 2: ALUNO 2

## 2.1 A gramática (GLC) (~1:30)

**🖥️ FAZER:** abrir `docs\GRAMATICA.md` (com o preview do Markdown: `Ctrl+Shift+V`) e mostrar as produções.

**🎤 FALAR:**
> "Obrigado, [Aluno 1]. Para a análise sintática a gente escreveu uma **gramática livre de contexto**. Aqui
> estão as produções principais.
> - Um `programa` é a palavra `programa`, um identificador, ponto e vírgula, as declarações, `inicio`, os
>   comandos, `fim` e ponto.
> - Um comando pode ser atribuição, leitura, escrita, `se` ou `enquanto`, cada um com sua produção.
> - As chaves significam repetição e os colchetes significam que a parte é opcional, como o `senao`."

**🖥️ FAZER:** apontar para `expr → exprE → exprRel → exprAd → termo → fator` e para a tabela de precedência.

> "Uma coisa importante é que a **precedência dos operadores está na própria gramática**. A expressão
> desce em níveis: `ou`, depois `e`, os relacionais, soma e subtração, multiplicação e divisão, até chegar
> no `fator`. Quanto mais embaixo, maior a precedência. Por isso multiplicação é calculada antes de soma,
> sem precisar de nenhuma regra extra."

## 2.2 Analisador sintático (~2:00)

**🖥️ FAZER:** abrir `src\parser.c` e mostrar o comentário do topo (a gramática repetida).

**🎤 FALAR:**
> "O analisador é **descendente recursivo**, do tipo **LL(1)**. A ideia é simples: **cada não-terminal da
> gramática vira uma função em C**. Tem a função `programa`, a `cmd`, a `expr`, a `termo`, a `fator`, e
> assim por diante."

**🖥️ FAZER:** `Ctrl+G`, linha **203**: a função `cmd()` com o `switch`.

> "Aqui está a função `cmd`. Ela olha **só o token atual**, que é o lookahead, e decide qual produção usar:
> - se é um identificador, é atribuição;
> - se é `leia`, é leitura;
> - se é `se`, é o comando condicional;
> - e se não for nenhum desses, é erro sintático.
>
> Isso funciona porque cada alternativa começa com um token diferente, por isso é LL(1)."

**🖥️ FAZER:** mostrar dentro do `case T_ID` as chamadas `consumir(T_ATRIB)`, `expr()` e `consumir(T_PV)`.

> "Veja como o código espelha a regra `ID := expr ;`: consome o `:=`, chama a função `expr` e consome o
> ponto e vírgula. A função `consumir` verifica se o token é o esperado; se não for, gera a mensagem de
> erro."

**🖥️ FAZER:** linha **324**: a função `termo()`.

> "As repetições da gramática, as chaves, viram laços `while`. Em `termo`, enquanto aparecer `*`, `/` ou
> `%`, ele continua lendo fatores. Isso também deixa os operadores associativos à esquerda."

> "Além de verificar, o parser constrói a **árvore sintática abstrata**, a AST, que é usada nas fases
> seguintes."

**🖥️ FAZER:**
```powershell
cls
.\miniport.exe exemplos\validos\04_logica.mp --ast
```
Rolar até a última linha `Escreva` e achar o `Op '+'` com o `Op '*'` embaixo.

> "Aqui está a AST. Nessa expressão `2 + 3 * 4`, o `*` ficou **mais fundo** na árvore que o `+`, então é
> calculado primeiro. É a precedência da gramática aparecendo na árvore."

**🖥️ FAZER:** erros sintáticos:
```powershell
cls
.\miniport.exe exemplos\invalidos\sintatico_falta_pv.mp
```
> "Agora entradas sintaticamente inválidas. Nesse arquivo falta o ponto e vírgula na linha 6. O léxico
> passou, porque todos os tokens são válidos, mas a **ordem** dos tokens não segue a gramática. A mensagem
> diz o que era esperado, depois de qual token, e o que foi encontrado."

```powershell
.\miniport.exe exemplos\invalidos\sintatico_sem_fimse.mp
```
> "E aqui o `se` não foi fechado com `fimse`. O parser esperava um comando, `senao` ou `fimse`, mas
> encontrou `fim`."

## 2.3 Análise semântica (~2:00)

**🖥️ FAZER:** abrir `exemplos\invalidos\semantico_tipo_atribuicao.mp`.

**🎤 FALAR:**
> "Agora a parte semântica, e aqui é importante entender a diferença. O **sintático verifica a forma**: se
> os tokens estão na ordem certa. O **semântico verifica o significado**: se aquilo faz sentido.
>
> Olha essa linha: `idade := "vinte";`. Pela gramática, ela está perfeita, porque é exatamente
> `ID := expressão ;`. Mas `idade` foi declarada como `inteiro`, e não faz sentido guardar um texto num
> inteiro."

**🖥️ FAZER:**
```powershell
cls
.\miniport.exe exemplos\invalidos\semantico_tipo_atribuicao.mp
```
> "Olha a saída: a **análise sintática deu OK**, e só depois a análise semântica rejeitou. Esse é o caso de
> entrada **sintaticamente válida e semanticamente inválida**. Na linha 10 também tem erro, porque um real
> não pode ir para um inteiro sem perder a parte decimal. Já a linha 11, inteiro indo para real, é
> permitida."

**🖥️ FAZER:** para contrastar:
```powershell
.\miniport.exe exemplos\invalidos\sintatico_igual.mp
```
> "Para comparar: aqui escreveram `x = 5` em vez de `x := 5`. Isso já é **erro sintático**, porque a forma
> está errada, e o programa nem chega no semântico."

**🖥️ FAZER:** abrir `src\semantic.c`. Mostrar a struct `Simbolo` e as funções `declarar()` (linha 55) e
`usar()` (linha 76).

> "Para fazer essa verificação, a gente usa uma **tabela de símbolos**: um vetor com o nome, o tipo e a linha
> onde cada variável foi declarada.
> - Na função `declarar`, se o nome já existe, é **declaração duplicada**.
> - Na função `usar`, se o nome não existe, é **variável não declarada**."

**🖥️ FAZER:** linha **109** (`tipo_expr`) e depois linha **185** (`atribuicao_compativel`).

> "A função `tipo_expr` calcula o tipo de cada expressão percorrendo a AST de baixo para cima. Um número
> inteiro é `inteiro`, e uma soma de inteiro com real dá `real`. Se os operandos não combinam, como texto
> vezes número, é erro. E a `atribuicao_compativel` define que só pode atribuir o mesmo tipo, ou inteiro
> para real.
>
> A gente também usa um tipo especial, o `TIPO_ERRO`, para não gerar erros em cascata: se uma parte da
> expressão já deu erro, a expressão inteira não gera outra mensagem."

**🖥️ FAZER:**
```powershell
cls
.\miniport.exe exemplos\invalidos\semantico_nao_declarada.mp
.\miniport.exe exemplos\invalidos\semantico_duplicada.mp
```
> "Aqui estão as outras regras funcionando: variável não declarada (repare que ele mostra as duas, `total` e
> `z`) e declaração duplicada, mostrando inclusive a linha da primeira declaração."

**🎤 PASSAGEM:**
> "Com o programa validado em todas as fases, o [Aluno 1] vai mostrar a execução e os testes."

---

# FECHAMENTO

## 3.1 Execução (Aluno 1, ~1:00)

**🖥️ FAZER:** abrir `src\interp.c` rapidamente na função `executar_comando` (linha 211).

**🎤 FALAR:**
> "O resultado final do nosso projeto é a **interpretação**. O interpretador percorre a AST e executa cada
> comando. Ele usa os tipos que o semântico anotou na árvore para saber se uma conta é inteira ou real."

**🖥️ FAZER:**
```powershell
cls
.\miniport.exe exemplos\validos\02_fatorial.mp
```
Quando aparecer "Digite um número inteiro:", digitar **6** e dar Enter. A saída deve ser `6! = 720`.

> "Aqui ele passou pelas quatro fases e executou: digitei 6 e ele calculou 720."

**🖥️ FAZER:**
```powershell
cls
.\miniport.exe exemplos\invalidos\execucao_divisao_zero.mp
```
> "Esse arquivo passa por todas as análises, mas tem uma divisão por zero. Esse erro **não dá para detectar
> antes de executar**, porque o valor de `d` vai mudando dentro do laço. Então é um erro de execução, e o
> interpretador para com a mensagem e a linha."

## 3.2 Bateria de testes (Aluno 1, ~0:40)

**🖥️ FAZER:**
```powershell
cls
.\testar.bat
```
> "Por fim, a gente fez um script que roda todos os exemplos: 6 válidos e 17 inválidos. Cada arquivo tem
> que parar na fase certa: os léxicos com código 2, os sintáticos com 3, os semânticos com 4 e o de
> execução com 5. Os 23 testes passaram."

## 3.3 Conclusão (Aluno 2, ~0:30)

**🖥️ FAZER:** voltar para o `README.md`.

**🎤 FALAR:**
> "Resumindo, a MiniPort passa pelas etapas de um compilador:
> - o pré-processador **prepara** o texto;
> - o léxico **reconhece** os tokens;
> - o sintático **organiza** esses tokens numa árvore seguindo a gramática;
> - o semântico **atribui significado**, verificando declarações e tipos;
> - no final, o interpretador executa.
>
> A documentação com a lista de tokens, a gramática e as regras semânticas está na pasta `docs`. Obrigado,
> professor!"

**🖥️ FAZER:** parar a gravação e conferir se a transcrição foi gerada.

---

## Se o professor perguntar depois…

| Pergunta | Resposta curta |
|---|---|
| Por que descendente recursivo e não LR? | A gramática não tem recursão à esquerda e cada alternativa começa com um token diferente, então um parser LL(1) resolve e o código fica parecido com a gramática. |
| O que é o lookahead? | É o token atual, que a gente olha para decidir qual produção aplicar, antes de consumi-lo. |
| Por que o pré-processador mantém os `\n`? | Para que as mensagens de erro das fases seguintes mostrem a linha certa do arquivo original. |
| Como o `fimse` evita ambiguidade? | Todo `se` tem fechamento obrigatório, então sempre se sabe a qual `se` um `senao` pertence (não existe o problema do "senão pendurado"). |
| Onde fica a AST? | Na struct `No`, em `src/ast.h`. O parser cria os nós, o semântico preenche `tipo_expr` e o interpretador percorre a árvore. |
| Por que divisão por zero não é erro semântico? | Porque depende de um valor que só existe durante a execução. |
| Por que `1 < 2 < 3` dá erro? | Na gramática, `exprRel` aceita só um operador relacional (é opcional, `[ ]`), então os relacionais não são associativos. |
| Por que o léxico continua após um erro e o sintático para? | No léxico é fácil se recuperar: é só pular o caractere. No sintático, depois de um erro o parser perde a referência de onde está na gramática, e continuar geraria mensagens falsas. |

## Dicas para a gravação
- Treinem uma vez inteira com cronômetro antes de gravar de verdade.
- Usem `cls` antes de cada comando para a tela ficar limpa.
- Se errar um comando, sem problema: expliquem o erro, porque isso também mostra domínio.
- Falem com calma. O tempo recomendado vai de 8 a 15 minutos, e dupla pode usar um pouco mais.
