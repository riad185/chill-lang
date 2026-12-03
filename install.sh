#!/bin/sh
# Install chill so you can run `chill file.chill` from anywhere.
set -e

if [ ! -f chill ]; then
    echo "building chill..."
    cc -O2 -Wall -Wextra -o chill chill.c -lm
fi

# Try system-wide install first, fall back to ~/.local/bin
if install -m 0755 chill /usr/local/bin/chill 2>/dev/null; then
    BIN=/usr/local/bin/chill
else
    mkdir -p ~/.local/bin
    install -m 0755 chill ~/.local/bin/chill
    BIN=~/.local/bin/chill
fi

echo ""
echo "✅ installed chill to $BIN"
echo ""
echo "Run a chill file from any folder:"
echo "  chill file.chill"
echo ""
echo "Example:"
echo "  chill samples/hello.chill"
