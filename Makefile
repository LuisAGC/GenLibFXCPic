CC ?= gcc
AR ?= ar
CFLAGS ?= -std=c99 -Wall -Wextra -O2

LIB := libgenlibfxcpic.a
INCLUDES := -I.

SRCS := \
	PCD8544/pcd8544.c \
	at_command_parser/at_command_parser.c \
	at_command_parser/at_commands_example.c \
	button/button.c \
	clicker/clicker.c \
	i2c_lcd_dma/i2c_lcd_dma.c \
	keypad/keypad.c \
	led/led.c \
	millis/millis.c

OBJS := $(SRCS:.c=.o)

.PHONY: all clean

all: $(LIB)

$(LIB): $(OBJS)
	$(AR) rcs $@ $^

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS) $(LIB)
