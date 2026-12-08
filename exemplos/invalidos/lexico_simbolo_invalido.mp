# ERRO LÉXICO: '@' e '$' não pertencem ao alfabeto da linguagem.
# O analisador léxico relata TODOS os erros, não só o primeiro.
programa erro;
inteiro x;
inicio
    x := 10 @ 2;
    escreva("valor: ", x $);
fim.
