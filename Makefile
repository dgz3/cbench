# optional
STD	?= c23
BINDIR ?= bin/

# hardcode
CC := clang
CFLAGS := -std=$(STD) -Wall -Wextra -pedantic
CPPFLAGS :=
LDFLAGS :=

BIN  := examples
SRCS := test.c
OBJS := $(SRCS:c=o)

all: $(OBJS)
	$(CC) $(LDFLAGS) $(BINDIR)$^ -o $(BINDIR)$(BIN)

$(OBJS): $(SRCS)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $^ -o $(BINDIR)$@

clean:
	rm -f $(BINDIR)*

.PHONY: all test clean
