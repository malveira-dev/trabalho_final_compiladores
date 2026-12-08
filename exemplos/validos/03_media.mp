/*
   Exemplo 3: média de três notas (tipo real)
   e situação do aluno.
*/
programa media;
real n1, n2, n3, media;
texto situacao;
inicio
    n1 := 7.5;
    n2 := 8;          # inteiro convertido automaticamente para real
    n3 := 5.25;

    media := (n1 + n2 + n3) / 3;

    se media >= 6.0 entao
        situacao := "aprovado";
    senao
        situacao := "reprovado";
    fimse

    escreva("Média: ", media);
    escreva("Situação: ", situacao);
fim.
