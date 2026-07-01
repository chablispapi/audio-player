CC = gcc
CFLAGS = -Wall -Wextra -o

mrend: mrend.c 
	$(CC) mrend.c ./thirdparty/wav.c ./thirdparty/endianness.c $(CFLAGS) mrend 

clean:
	rm mrend
