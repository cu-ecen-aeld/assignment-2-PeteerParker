# Default compiler
CC = $(CROSS_COMPILE)gcc

CFLAGS = -Wall -Werror -g
LDFLAGS =

TARGET = writer
SRC = writer.c
OBJ = $(SRC:.c=.o)

# Default target
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(LDFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean
