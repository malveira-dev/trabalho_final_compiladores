# ERRO SEMÂNTICO: a condição do 'se'/'enquanto' precisa ser do tipo logico.
programa erro;
inteiro x;
inicio
    x := 3;
    se x entao
        escreva("x");
    fimse
    enquanto x + 1 faca
        x := x - 1;
    fimenquanto
fim.
