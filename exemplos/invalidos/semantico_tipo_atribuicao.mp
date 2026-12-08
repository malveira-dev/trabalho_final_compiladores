# ERRO SEMÂNTICO: tipos incompatíveis em atribuições.
# A gramática aceita "ID := expr;", mas não faz sentido guardar
# um texto num inteiro ou um real num inteiro.
programa erro;
inteiro idade;
real altura;
inicio
    idade := "vinte";
    altura := 1.75;
    idade := altura;
    altura := idade;     # este é permitido: inteiro -> real
fim.
