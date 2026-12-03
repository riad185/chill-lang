#!/bin/sh
# Install chill to /usr/local/bin so it's on your PATH
set -e

PREFIX="${PREFIX:-/usr/local}"
BIN="$PREFIX/bin/chill"

if [ ! -f chill ]; then
    echo "building chill..."
    cc -O2 -Wall -Wextra -o chill chill.c -lm
fi

echo "installing chill to $BIN ..."
install -m 0755 chill "$BIN"

echo ""
echo "installed. run from anywhere:"
echo "  chill file.chill"
echo ""
echo "try:"
echo '  chill samples/hello.chill'
