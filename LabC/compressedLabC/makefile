# Default target to build both myshell and mypipeline
all: myshell mypipeline

# Build myshell executable
myshell: myshell.o LineParser.o
	gcc -m32 -Wall -g myshell.o LineParser.o -o myshell

# Build mypipeline executable
mypipeline: mypipeline.o
	gcc -m32 -Wall -g mypipeline.o -o mypipeline

# Compile myshell source file
myshell.o: myshell.c LineParser.h
	gcc -m32 -Wall -g -c myshell.c -o myshell.o

# Compile LineParser source file
LineParser.o: LineParser.c LineParser.h
	gcc -m32 -Wall -g -c LineParser.c -o LineParser.o

# Compile mypipeline source file
mypipeline.o: mypipeline.c
	gcc -m32 -Wall -g -c mypipeline.c -o mypipeline.o

# Clean up generated files
.PHONY: clean

clean:
	rm -f LineParser.o myshell.o mypipeline.o myshell mypipeline