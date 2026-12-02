CC = gcc

CFLAGS = -Wall -Wextra

all: Fila_Banco

Fila_Banco: main.o queue.o
	$(CC) $(CFLAGS) -o Fila_Banco main.o queue.o

main.o: main.c queue.h
	$(CC) $(CFLAGS) -c -o main.o main.c

queue.o: queue.c queue.h
	$(CC) $(CFLAGS) -c -o queue.o queue.c

clean:
	rm -f Fila_Banco main.o queue.o