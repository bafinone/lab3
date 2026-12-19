CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2 -finput-charset=UTF-8 -fexec-charset=UTF-8

ifeq ($(OS),Windows_NT)
EXE = .exe
else
EXE =
endif

APP_OBJECTS = main.o stack.o sequence.o sort.o storage.o
BENCH_OBJECTS = benchmark.o stack.o sequence.o sort.o

all: LABA3$(EXE) benchmark$(EXE)

LABA3$(EXE): $(APP_OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(APP_OBJECTS)

benchmark$(EXE): $(BENCH_OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(BENCH_OBJECTS)

main.o: main.c stack.h sequence.h sort.h storage.h
stack.o: stack.c stack.h
sequence.o: sequence.c sequence.h stack.h
sort.o: sort.c sort.h
storage.o: storage.c storage.h
benchmark.o: benchmark.c sequence.h sort.h

bench: benchmark$(EXE)
	.\benchmark$(EXE)

graph: bench
	py -3 plot_benchmark.py

clean:
	cmd /C "del /Q *.o LABA3.exe benchmark.exe benchmark.csv benchmark.png 2>NUL"

.PHONY: all bench graph clean