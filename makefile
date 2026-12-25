make	:	./src/main.c
	cc ./src/main.c -W -Wall -Wextra -o calc -lm

clean	:	calc
	rm calc && echo "removed calc"
