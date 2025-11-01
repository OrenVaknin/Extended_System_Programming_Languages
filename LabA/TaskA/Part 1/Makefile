# format is target-name: target dependencies

#{-tab-}actions

# All Targets

all: main

main: main.o
	gcc -g -m32 -Wall -o main main.o

main.o: main.c
	gcc -m32 -g -Wall -c -o main.o main.c

.PHONY: clean

clean:
	rm -f *.o main
