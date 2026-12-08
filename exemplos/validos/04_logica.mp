# Exemplo 4: tipo logico, operadores e/ou/nao, concatenação e resto (%)
programa logica;
inteiro x;
logico par, grande;
texto msg;
inicio
    x := 14;
    par := x % 2 = 0;
    grande := x > 10;

    escreva("x é par? ", par);
    escreva("x é grande? ", grande);

    se par e nao grande entao
        msg := "par e pequeno";
    senao
        se par ou grande entao
            msg := "par " + "ou grande";      # + também concatena textos
        fimse
    fimse
    escreva("Resultado: ", msg);
    escreva("Precedência: 2 + 3 * 4 = ", 2 + 3 * 4, " e (2 + 3) * 4 = ", (2 + 3) * 4);
fim.
