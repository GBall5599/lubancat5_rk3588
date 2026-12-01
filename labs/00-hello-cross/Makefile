CROSS_COMPILE ?=
CC            := $(CROSS_COMPILE)gcc
CFLAGS        := -Wall -Wextra -O2 -g
TARGET        := hello_rk3588
SRCS          := main.c
BOARD         ?= cat@192.168.1.100
REMOTE_DIR    ?= ~

.PHONY: all clean deploy

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $^
	@file $@

deploy: $(TARGET)
	scp $(TARGET) $(BOARD):$(REMOTE_DIR)/

clean:
	rm -f $(TARGET)
