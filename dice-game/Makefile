.PHONY: all, clean
all: play

clean:
	rm -f *.o play

FLAGS = -Wall -Werror

display.o: display.c disp.h
	gcc $(FLAGS) -c display.c -o display.o

play.o: play.c run.h
	gcc $(FLAGS) -c play.c -o play.o

run.o: run.c disp.h run.h
	gcc $(FLAGS) -c run.c -o run.o

play: play.o display.o run.o disp.h run.h
	gcc play.o display.o run.o -o play