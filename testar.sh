#!/bin/sh
# Versao Linux/Git Bash de testar.bat (mesmas regras de codigo de saida).
BIN=./miniport; [ -x ./miniport.exe ] && BIN=./miniport.exe
ok=0; falha=0
for f in exemplos/validos/*.mp exemplos/invalidos/*.mp; do
    nome=$(basename "$f" .mp)
    case "$nome" in
        preproc_*) esp=2 ;;
        lexico_*)   esp=2 ;;
        sintatico_*) esp=3 ;;
        semantico_*) esp=4 ;;
        execucao_*) esp=5 ;;
        *)          esp=0 ;;
    esac
    entrada="${f%.mp}.in"; [ -f "$entrada" ] || entrada=/dev/null
    if [ "$1" = "-v" ]; then echo "------------------------------ $f"; "$BIN" "$f" < "$entrada"; cod=$?
    else "$BIN" "$f" < "$entrada" >/dev/null 2>&1; cod=$?; fi
    if [ "$cod" = "$esp" ]; then ok=$((ok+1)); echo "[OK]    $f (codigo $cod)"
    else falha=$((falha+1)); echo "[FALHA] $f (esperado $esp, obtido $cod)"; fi
done
echo; echo "Resultado: $ok teste(s) OK, $falha falha(s)"
[ "$falha" = 0 ]
