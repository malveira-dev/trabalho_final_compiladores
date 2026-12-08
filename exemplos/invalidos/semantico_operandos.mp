# ERRO SEMÂNTICO: operandos incompatíveis nas operações.
programa erro;
inteiro x;
texto nome;
logico ok;
inicio
    nome := "Ana";
    x := nome * 2;          # texto * inteiro
    ok := verdadeiro + 1;   # logico + inteiro
    x := 7.5 % 2;           # % só para inteiros
fim.
