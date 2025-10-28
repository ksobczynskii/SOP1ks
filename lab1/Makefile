COMP=gcc
FLAGS= -Wall -fsanitize=address

l1-1: l1-1.c
	${COMP} ${FLAGS} l1-1.c -o l1-1

l1-2: l1-2.c
	${COMP} ${FLAGS} l1-2.c -o l1-2
prog12: prog12.c
	${COMP} ${FLAGS} prog12.c -o prog12
prog13: prog13.c
	${COMP} ${FLAGS} prog13.c -o prog13
zad1: zad1.c
	${COMP} ${FLAGS} zad1.c -o zad1
.PHONY: clean
clean:
	rm -rf prog13 prog12 prog14 l1-1 l1-2 zad1