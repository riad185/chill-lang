CC      ?= cc
CFLAGS  ?= -O2 -Wall -Wextra
LDLIBS  := -lm

SRC     := chill.c
BIN     := chill
PREFIX  ?= /usr/local

.PHONY: all clean install uninstall run test

all: $(BIN)

$(BIN): $(SRC)
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

install: $(BIN)
	install -m 0755 $(BIN) $(DESTDIR)$(PREFIX)/bin/chill

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/chill

run: $(BIN)
	./$(BIN) samples/hello.chill

test: $(BIN)
	@printf 'Riad\n' | ./$(BIN) samples/hello.chill > /dev/null && echo "hello.chill OK"
	@./$(BIN) samples/math.chill > /dev/null && echo "math.chill OK"
	@echo "all tests passed"

clean:
	rm -f $(BIN)
