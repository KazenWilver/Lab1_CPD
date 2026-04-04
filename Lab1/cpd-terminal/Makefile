# Compilador e Flags
CC = gcc
CFLAGS = -g -Wall -pthread

# O alvo principal pedido no guião
cpd-terminal: cpd-terminal.o list.o commandlinereader.o
	$(CC) $(CFLAGS) -o cpd-terminal cpd-terminal.o list.o commandlinereader.o

# Compilar os ficheiros individuais
cpd-terminal.o: cpd-terminal.c list.h commandlinereader.h
	$(CC) $(CFLAGS) -c cpd-terminal.c

list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c

commandlinereader.o: commandlinereader.c commandlinereader.h
	$(CC) $(CFLAGS) -c commandlinereader.c

# Alvo para limpar ficheiros temporários
clean:
	rm -f *.o cpd-terminal