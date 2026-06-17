CC = gcc
CFLAGS = -Wall -g
LDFLAGS = -lm

SRC = main.c probability_functions.c resource_functions.c
OBJ = $(SRC:.c=.o)

main: $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o main

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) main
