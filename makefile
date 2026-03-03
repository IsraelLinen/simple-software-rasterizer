CC = gcc

CFLAGS = -Wall -O2 -Iinclude $(shell sdl2-config --cflags)
LDFLAGS = -lm $(shell sdl2-config --libs)

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)
TARGET = rasterizer

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(OBJ) $(TARGET)