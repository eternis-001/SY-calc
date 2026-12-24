make	:	calc
	cc main.c -W -Wall -Wextra -o calc -lm

clean	:	calc
	rm calc && clear
