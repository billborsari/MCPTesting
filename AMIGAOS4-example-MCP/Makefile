CC = ppc-amigaos-gcc
CFLAGS = -O2 -Wall
LDFLAGS = -lauto

TARGET = WindowTest

all: $(TARGET)

$(TARGET): window_test.c
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

clean:
	rm -f $(TARGET)
