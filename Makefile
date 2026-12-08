# Compila o interpretador MiniPort:  make   |   make testar   |   make limpar
CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2
SRC    = src/main.c src/preproc.c src/lexer.c src/ast.c src/parser.c src/semantic.c src/interp.c

miniport: $(SRC) src/*.h
	$(CC) $(CFLAGS) -o miniport $(SRC)

testar: miniport
	sh testar.sh

limpar:
	rm -f miniport miniport.exe
