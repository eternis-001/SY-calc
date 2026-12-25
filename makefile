make	:	./src/main.c
	cc ./src/main.c ./src/shunting_yard.c -W -Wall -Wextra -g -o calc -lm

clean	:	calc
	rm calc && echo "removed calc"
