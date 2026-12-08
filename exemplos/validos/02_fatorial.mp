# Exemplo 2: fatorial de um número lido do teclado
programa fatorial;
inteiro n, i, fat;
inicio
    escreva("Digite um número inteiro:");
    leia(n);

    fat := 1;
    i := 1;
    enquanto i <= n faca      # repete enquanto i não passar de n
        fat := fat * i;
        i := i + 1;
    fimenquanto

    escreva(n, "! = ", fat);
fim.
