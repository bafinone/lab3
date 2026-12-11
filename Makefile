CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2

APP_OBJECTS = main.o stack.o sort.o sequence.o storage.o
BENCH_OBJECTS = benchmark.o sort.o sequence.o

.PHONY: all bench graph clean

all: lab3 benchmark

lab3: $(APP_OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(APP_OBJECTS)

benchmark: $(BENCH_OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(BENCH_OBJECTS)

main.o: main.c stack.h sort.h sequence.h storage.h
stack.o: stack.c stack.h
sort.o: sort.c sort.h
sequence.o: sequence.c sequence.h
storage.o: storage.c storage.h
benchmark.o: benchmark.c sequence.h sort.h

bench: benchmark
	./benchmark

graph: bench
	py -3 plot_benchmark.py

clean:
	rm -f lab3 benchmark *.o benchmark.csv benchmark.png
