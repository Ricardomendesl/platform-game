CC = gcc

CFLAGS = -Wall

ALLEGRO_LIBS = $(shell pkg-config allegro-5 allegro_main-5 allegro_font-5 allegro_primitives-5 allegro_image-5 --libs --cflags)

SOURCES = AggressiveSquares.c mapelementos.c Square.c Joystick.c

OBJECTS = $(SOURCES:.c=.o)

EXEC = AS

all: $(EXEC)

$(EXEC): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(ALLEGRO_LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(EXEC)
	./$(EXEC)

clean:
	rm -f $(OBJECTS) $(EXEC)

.PHONY: all clean run