# ERRO DE EXECUÇÃO: passa por todas as análises (léxica, sintática e
# semântica), mas a divisão por zero só pode ser detectada ao executar,
# porque o valor de 'd' só é conhecido em tempo de execução.
programa erro;
inteiro a, d;
inicio
    a := 10;
    d := 5;
    enquanto d >= 0 faca
        escreva("10 / ", d, " = ", a / d);
        d := d - 1;
    fimenquanto
fim.
