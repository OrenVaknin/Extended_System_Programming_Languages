all: clean program 

program: menu_map.o
	gcc -Wall -m32 -g -o program menu_map.o

menu_map.o: menu_map.c
	gcc -Wall -m32 -c menu_map.c

clean:
	rm -f menu_map.o program