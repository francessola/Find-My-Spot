CC = gcc
CFLAGS = -Wall -Wextra -Werror

CONSOLE_SRC = src/main.c src/operaciones.c src/visualizacion.c
GUI_SRC = src/gui.c src/operaciones.c
RAYLIB_FLAGS = $(shell pkg-config --static --cflags --libs raylib)

.PHONY: all console gui run run-gui clean

all: console

console: findmyspot

findmyspot: $(CONSOLE_SRC) src/parqueo.h
	$(CC) $(CFLAGS) $(CONSOLE_SRC) -o findmyspot

gui: findmyspot_gui

findmyspot_gui: $(GUI_SRC) src/parqueo.h
	$(CC) $(CFLAGS) $(GUI_SRC) -o findmyspot_gui $(RAYLIB_FLAGS) -lm

run: console
	./findmyspot

run-gui: gui
	./findmyspot_gui

clean:
	rm -f findmyspot findmyspot_gui
