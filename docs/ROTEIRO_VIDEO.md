# Roteiro do vídeo (8 a 15 minutos)

Grave pelo Teams com a **transcrição ligada**, compartilhando a tela, com o VS Code e um terminal abertos na
pasta do projeto. O professor avisa que ler um roteiro pronto não garante a nota: use os tópicos abaixo como
lembrete e explique com suas palavras. Em dupla, dividam os blocos (sugestão: A = blocos 1, 2 e 5;
B = blocos 3 e 4).

Antes de gravar, rode `build.bat` e `testar.bat` para conferir que está tudo OK.

---

## Bloco 1: a linguagem (~1,5 min)
- **Finalidade**: linguagem didática, em português, para cálculos e algoritmos simples. O resultado final é
  um **interpretador**.
- Mostre `exemplos/validos/02_fatorial.mp`. Aponte:
  - estrutura `programa ... inicio ... fim.`;
  - declarações com tipo;
  - `leia`, `escreva`, `enquanto`, `:=`;
  - os dois tipos de comentário.
- Mostre a tabela de comandos do `README.md`.
- Mostre o pipeline das fases no topo do `src/main.c`.

## Bloco 2: pré-processamento e léxico (~2,5 min)
- **Pré-processador** (`src/preproc.c`): é uma máquina de estados com NORMAL, STRING, COM_LINHA e COM_BLOCO.
  Explique:
  - os comentários somem, mas as quebras de linha ficam, para os números de linha continuarem certos;
  - dentro de string nada é alterado (um `#` dentro de `"..."` não é comentário).
- Rode `miniport.exe exemplos\validos\03_media.mp --pre` e compare com o arquivo original.
- **Léxico** (`src/lexer.c`, função `analisar_lexico`). Mostre:
  - onde cada token é reconhecido: identificador e tabela `RESERVADAS[]`, números (inteiro/real), strings;
  - que os operadores de 2 caracteres são testados antes dos de 1 (`<=` antes de `<`);
  - o bloco final de **erro léxico**.
- Rode `miniport.exe exemplos\validos\01_ola.mp --tokens`.
- Rode `miniport.exe exemplos\invalidos\lexico_simbolo_invalido.mp`. Ressalte que ele mostra **os dois**
  erros, porque o lexer continua depois do primeiro.

## Bloco 3: gramática e analisador sintático (~3 min)
- Abra `docs/GRAMATICA.md` e mostre as produções.
- Explique a precedência: `expr -> exprE -> exprRel -> exprAd -> termo -> fator`. Quanto mais embaixo, maior
  a prioridade.
- Abra `src/parser.c`:
  - **cada não-terminal é uma função** (`cmd()`, `expr()`, `termo()`, `fator()`);
  - o `switch` de `cmd()` escolhe a produção pelo token atual, ou seja, LL(1) com 1 token de lookahead;
  - `consumir()` confere o terminal esperado e, se ele não estiver lá, chama `erro()`;
  - as repetições `{ }` viram `while`.
- Rode `miniport.exe exemplos\validos\04_logica.mp --ast` e mostre que `2 + 3 * 4` fica com o `*` mais fundo
  na árvore.
- Erros sintáticos:
  - `miniport.exe exemplos\invalidos\sintatico_falta_pv.mp`;
  - `miniport.exe exemplos\invalidos\sintatico_sem_fimse.mp`.

## Bloco 4: semântica (~2,5 min)
- **Diferença sintático x semântico**: o sintático verifica a forma; o semântico verifica o significado.
- Abra `exemplos\invalidos\semantico_tipo_atribuicao.mp`. Mostre que `idade := "vinte";` segue a regra
  `ID ':=' expr ';'`, mas não faz sentido.
- Rode esse arquivo. A saída mostra `[3/4] Análise sintática ... OK` e depois o erro semântico. **Este é o
  caso exigido no PDF.**
- Para contrastar, rode `sintatico_igual.mp` (`idade = 5;`). Ali o erro já é sintático.
- Abra `src/semantic.c`:
  - a tabela de símbolos, com `declarar()` e `usar()`;
  - `tipo_expr()`, que calcula os tipos de baixo para cima;
  - `atribuicao_compativel()`: inteiro vai para real, mas real não vai para inteiro;
  - o TIPO_ERRO, que evita erros em cascata.
- Rode `semantico_nao_declarada.mp` e `semantico_duplicada.mp`.

## Bloco 5: execução e testes (~2 min)
- Execute com entrada digitada: `miniport.exe exemplos\validos\02_fatorial.mp` e digite 6 (o resultado deve
  ser 720).
- Rode `miniport.exe exemplos\validos\06_primos.mp`.
- Rode `miniport.exe exemplos\invalidos\execucao_divisao_zero.mp` e explique por que esse erro só aparece na
  execução: o valor de `d` muda dentro do laço.
- Rode `testar.bat`: 23 testes, cada um parando na fase esperada. Explique os códigos de saída.
- Encerre resumindo as fases: o compilador **reconhece** (léxico), **organiza** (sintático/AST) e **atribui
  significado** (semântico) ao código.

---

## Perguntas que o professor pode fazer
- *Por que LL(1) e não LR?* A gramática não tem recursão à esquerda e cada alternativa começa com um token
  diferente, então um parser descendente recursivo basta e é fácil de ler.
- *O que é lookahead?* É o token atual, usado para decidir a produção sem consumi-lo.
- *Por que o pré-processador mantém os `\n`?* Para que as mensagens de erro das fases seguintes mostrem a
  linha do arquivo original.
- *Como `fimse` evita a ambiguidade do "senão pendurado"?* Todo `se` tem um fechamento explícito, então
  sempre se sabe a qual `se` um `senao` pertence.
- *Onde fica a AST?* Em `src/ast.h`, na struct `No`. O parser cria os nós, o semântico preenche `tipo_expr` e
  o interpretador percorre a árvore.
- *Por que divisão por zero não é erro semântico?* Porque depende de um valor que só existe em tempo de
  execução.
