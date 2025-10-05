CC = gcc
CFLAGS = -std=c99 -O2 -Wall

SRC = src/main.c src/inventory.c src/billing.c src/sales.c src/utils.c
OUT = pharmatech

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)
