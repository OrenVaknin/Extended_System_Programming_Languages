#chatGPT and myself
all: my_echo

my_echo: my_echo.o
	gcc -g -m32 -Wall -o my_echo my_echo.o

my_echo.o: my_echo.c
	gcc -m32 -g -Wall -c -o my_echo.o my_echo.c

.PHONY: clean

clean:
	rm -f *.o my_echo

