# Makefile - pentru proiectul de filtrare

# Compilator și opțiuni
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -IHeaders

# Sursa principală și modulele
SRC := $(wildcard src/*.c filters/*.c utils/*.c)

# Convertim sursele în obiecte
OBJ = $(SRC:.c=.o)

# Numele executabilului
EXEC = filter_program

# Ținta implicită
all: $(EXEC)

# Legare obiecte într-un executabil
$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

# Curățare obiecte și executabil
clean:
	rm -f $(OBJ) $(EXEC)
