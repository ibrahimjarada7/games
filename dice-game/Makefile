CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic

.PHONY: all clean
all: play

play: play.o display.o run.o
	$(CC) $(CFLAGS) $^ -o $@

play.o: play.c run.h
	$(CC) $(CFLAGS) -c $< -o $@

display.o: display.c disp.h
	$(CC) $(CFLAGS) -c $< -o $@

run.o: run.c disp.h run.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f play.o display.o run.o play
