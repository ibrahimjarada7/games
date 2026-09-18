.PHONY: all, clean

all: order

clean:
	rm -f order.o disp.o order		

CFLAGS = -Wall -Werror

order.o: order.c disp.h
	gcc $(CFLAGS) -c order.c -o order.o


disp.o: disp.c disp.h
	gcc $(CFLAGS) -c disp.c -o disp.o

order: order.o disp.o
	gcc order.o disp.o -o order
