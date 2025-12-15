CC = gcc
CFLAGS = -O3 -march=native -Wall -Wextra -Iinclude
LDFLAGS =
PREFIX = .

SRC = src/sig.c
OBJ = build/sig.o

.PHONY: all clean

all: lib/libsig.so bin/bench_native


build:
	mkdir -p build

lib/libsig.so: build $(SRC)
	$(CC) $(CFLAGS) -fPIC -c src/sig.c -o build/sig.o
	mkdir -p lib
	$(CC) -shared -o lib/libsig.so build/sig.o

bin/bench_native: build src/bench_native.c build/sig.o
	mkdir -p bin
	$(CC) $(CFLAGS) src/bench_native.c build/sig.o -lm -o bin/bench_native

build/sig.o: src/sig.c | build
	$(CC) $(CFLAGS) -fPIC -c src/sig.c -o build/sig.o

clean:
	rm -rf build lib bin