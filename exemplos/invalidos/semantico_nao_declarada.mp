# ERRO SEMÂNTICO: uso de variável não declarada.
# Sintaticamente está tudo certo (ID ':=' expr ';'), mas 'total' e 'z'
# nunca foram declaradas.
programa erro;
inteiro x;
inicio
    x := 1;
    total := x + z;
fim.
