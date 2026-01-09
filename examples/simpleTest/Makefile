# Compiler and flags
CC = g++
CFLAGS = -L../out -lwt

TARGET = test

# Default target
all: $(TARGET)

$(TARGET): main.cpp
	$(CC) main.cpp $(CFLAGS) -o $@ 

.PHONY: all

