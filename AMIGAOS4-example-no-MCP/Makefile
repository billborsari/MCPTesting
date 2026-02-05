CC = ppc-amigaos-gcc
CFLAGS = -O2 -Wall
LDFLAGS = -lauto

TARGET = window_test
SRCS = window_test.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET) $(OBJS)
