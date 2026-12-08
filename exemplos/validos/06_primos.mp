# Exemplo 6: lista os números primos até um limite lido do teclado
programa primos;
inteiro limite, n, d, qtd;
logico primo;
inicio
    escreva("Mostrar primos até:");
    leia(limite);
    qtd := 0;
    n := 2;
    enquanto n <= limite faca
        primo := verdadeiro;
        d := 2;
        enquanto d * d <= n e primo faca
            se n % d = 0 entao
                primo := falso;
            fimse
            d := d + 1;
        fimenquanto
        se primo entao
            escreva(n, " é primo");
            qtd := qtd + 1;
        fimse
        n := n + 1;
    fimenquanto
    escreva("Total de primos: ", qtd);
fim.
