CC = gcc
CFLAGS = -std=c99 -O2 -Wall -Wextra

editor: main.o stack.o
	$(CC) main.o stack.o -o editor
main.o: main.c stack.h
	$(CC) $(CFLAGS) -c main.c
stack.o: stack.c stack.h stack_stats.h
	$(CC) $(CFLAGS) -c stack.c
clean:
	rm -f *.o editor
