make	:	calc
	cc calc.c -W -Wall -Wextra -o calc -lm

clean	:	calc
	rm calc && clear
