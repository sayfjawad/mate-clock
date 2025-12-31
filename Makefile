CC=gcc
CFLAGS=`pkg-config --cflags gtk+-3.0`
LIBS=`pkg-config --libs gtk+-3.0`

all: clock

clock: clock.c
	$(CC) clock.c -o clock $(CFLAGS) $(LIBS)

clean:
	rm -f clock