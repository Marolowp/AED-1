CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -Iinclude
SOURCES = src/main.c src/abb_instalacoes.c src/abb_equipes.c src/chamados.c
TARGET = central_despacho

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) include/modelos.h include/abb_instalacoes.h include/abb_equipes.h include/chamados.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	$(RM) $(TARGET) $(TARGET).exe
