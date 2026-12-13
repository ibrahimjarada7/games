CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic

.PHONY: all clean
all: order

order: order.o disp.o
	$(CC) $(CFLAGS) $^ -o $@

order.o: order.c disp.h
	$(CC) $(CFLAGS) -c $< -o $@

disp.o: disp.c disp.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f order.o disp.o order
