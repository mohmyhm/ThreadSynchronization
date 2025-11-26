CC=gcc
LIBS=-lm -lpthread

all: thr_atomic thr_reduce
thr_atomic : thr_atomic.o
thr_reduce : thr_reduce.o

	$(CC) thr_atomic.o -o thr_atomic $(LIBS)
	$(CC) thr_reduce.o -o thr_reduce $(LIBS)


thr_atomic.o: thr_atomic.c
	$(CC) -c thr_atomic.c -o thr_atomic.o

thr_reduce.o: thr_reduce.c
	$(CC) -c thr_reduce.c -o thr_reduce.o
