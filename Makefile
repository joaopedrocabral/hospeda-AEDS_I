CC = clang
CFLAGS = -std=c11 -Wall -Wextra -Iinclude
TARGET = hospeda
SOURCES = src/main.c $(wildcard src/Algoritmos/*.c src/Auxiliares/*.c src/Entidades/*.c)
HEADERS = $(wildcard include/Algoritmos/*.h include/Auxiliares/*.h include/Entidades/*.h)

ifeq ($(OS),Windows_NT)
    EXE = .exe
    RUN = ./$(TARGET)$(EXE)
    RM = del /Q
else
    EXE =
    RUN = ./$(TARGET)
    RM = rm -f
endif

all: $(TARGET)$(EXE)

$(TARGET)$(EXE): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)$(EXE)

run: $(TARGET)$(EXE)
	$(RUN)

clean:
ifeq ($(OS),Windows_NT)
	-$(RM) $(TARGET)$(EXE) 2>NUL
else
	$(RM) $(TARGET)$(EXE)
endif

.PHONY: all run clean
