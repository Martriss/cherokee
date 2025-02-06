CC = gcc
CFLAGS = -Wall -Wextra -Werror -g -Iincludes -lpthread  
TARGET = cherokee
SRCS = main.c src/server.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

clean:
	rm -f $(OBJS) $(TARGET)
