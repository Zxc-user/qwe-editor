CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c99
TARGET = qwe

SRCS = main.c terminal.c

OBJS = $(SRCS:.c=.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(CFLAGS)

%.o: %.c
	$(CC) -c $< -o $@ $(CFLAGS)

run: all
	@if [ -f ./$(TARGET) ]; then ./$(TARGET); else echo "compilation error"; exit 1; fi

clean:
	rm -f $(TARGET) $(OBJS)
