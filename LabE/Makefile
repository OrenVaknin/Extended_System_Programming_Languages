# .SILENT: all clean compile link run

# .PHONY: all clean compile link run

# all: clean compile link

# compile:
# 	gcc -g -m32 -Wall -c -o myELF.o myELF.c


# link:
# 	gcc -m32 -D_FILE_OFFSET_BITS=64 -o myELF myELF.o
	
# clean:
# 	rm -f *.o myELF

# run:
# 	./myELF
# #all: myELF

# #myELF: myELF.o
# #	gcc -g -m32 -Wall -o myELF myELF.o

# #myELF.o: myELF.c
# #	gcc -m32 -g -Wall -c -o myELF.o myELF.c

# #.PHONY: clean

# #clean:
# #	rm -f *.o myELF
	
CC = gcc
CFLAGS = -Wall -Wextra -g -m32 -D_FILE_OFFSET_BITS=64
TARGET = myELF
OBJS = myELF.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

myELF.o: myELF.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
