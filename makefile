CC = gcc
main : main.c main_function.o #target : dependency
	$(CC) -o $@ $^

main_function.o : main_function.c main_function.h
	$(CC) -c $<

clean : 
	rm *.o main