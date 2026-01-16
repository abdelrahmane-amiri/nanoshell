SRC = main.c
OBJ = $(SRC:.c=.o)

nanoshell: $(OBJ)
	gcc $(OBJ) -o nanoshell

%.o: %.c
	gcc -c $< -o $@
