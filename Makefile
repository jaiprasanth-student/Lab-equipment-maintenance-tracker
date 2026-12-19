CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
SOURCES = main.c input.c equipment.c booking.c maintenance.c reports.c
OBJECTS = $(SOURCES:.c=.o)

all: LabCare

LabCare: $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) LabCare LabCare.exe

.PHONY: all clean
