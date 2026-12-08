# Exemplo 5: tabuada com laços aninhados
programa tabuada;
inteiro i, j;
inicio
    i := 1;
    enquanto i <= 3 faca
        j := 1;
        enquanto j <= 5 faca
            escreva(i, " x ", j, " = ", i * j);
            j := j + 1;
        fimenquanto
        escreva("----------");
        i := i + 1;
    fimenquanto
fim.
