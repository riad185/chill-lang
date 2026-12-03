CC      ?= gcc
CFLAGS  ?= -O2 -Wall -Wextra
LDLIBS  := -lm

SRC     := chill.c
BIN     := chill

.PHONY: all clean run test

all: $(BIN)

$(BIN): $(SRC)
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

run: $(BIN)
	./$(BIN) samples/hello.chill

test: $(BIN)
	@printf 'Riad\n' | ./$(BIN) samples/hello.chill > /dev/null && echo "hello.chill OK"
	@./$(BIN) samples/math.chill > /dev/null && echo "math.chill OK"
	@echo "all tests passed"

clean:
	rm -f $(BIN)
