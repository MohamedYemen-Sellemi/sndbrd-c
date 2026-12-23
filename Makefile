CC 		   = gcc
CFLAGS	 = -Wall -Wextra -std=c11 -O2 -Ithird_party
LDFLAGS	 = -lpulse-simple -lpulse -lm

SRCS     = src/main.c src/decoder.c
TARGET	 = sndbrd

all: $(TARGET)

$(TARGET): $(SRCS)
			$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

clean:
			rm -f $(TARGET)