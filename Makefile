
SRC_DIR=../src/
CFLAGS=-Wall -Wextra 

all:test
	./test


Vec.o: $(SRC_DIR)Vec.c
	gcc $(CFLAGS) -c -o Vec.o $(SRC_DIR)Vec.c

test.o: test.c
	gcc $(CFLAGS) -c -o test.o test.c


test:Vec.o test.o
	gcc $(CFLAGS) -o test test.o Vec.o -I$(SRC_DIR)src

clean:
	rm Vec
	rm test
