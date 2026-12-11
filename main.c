# Compilateur et options
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude

# Nom de l'executable attendu par le sujet
TARGET = crashTech

# Dossiers du projet
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj

# Fichiers sources (.c) et objets (.o)
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# Regle par defaut : compile le projet
all: $(TARGET)

# Edition des liens pour creer l'executable final
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Compilation separee de chaque .c en .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage des fichiers generes a la compilation
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean
