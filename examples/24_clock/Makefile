# the flags of the course
CFLAGS = -std=c99 -pedantic-errors
CFLAGS += -Wall -Wextra -g
CFLAGS += -Werror=return-type

# link the object files
main: main.o Minutes.o
	gcc main.o Minutes.o -o main

# a changed header compiles again
main.o: main.c Day.h Minutes.h
	gcc $(CFLAGS) -c main.c

Minutes.o: Minutes.c Day.h Minutes.h
	gcc $(CFLAGS) -c Minutes.c

# remove what make has built
clean:
	rm -f main main.o Minutes.o
