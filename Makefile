CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c99
TARGET = qwe

.PHONY: all run clean

all: $(TARGET)

$(TARGET): main.o terminal.o gapbuffer.o
	$(CC) main.o terminal.o gapbuffer.o -o $(TARGET) $(CFLAGS)

main.o: main.c function.h gap_buffer.h
	$(CC) -c main.c -o main.o $(CFLAGS)

terminal.o: terminal.c function.h
	$(CC) -c terminal.c -o terminal.o $(CFLAGS)

gap_buffer.o: gapbuffer.c gapbuffer.h
	$(CC) -c gapbuffer.c -o gapbuffer.o $(CFLAGS)

run: all
	@if [ -f ./$(TARGET) ]; then ./$(TARGET); else echo "Ошибка сборки!"; exit 1; fi

clean:
	rm -f $(TARGET) main.o terminal.o gapbuffer.o
