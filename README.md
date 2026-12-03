# chill

A tiny coding language that reads like English. Simpler than Python. Written in C.

```chill
say "hello world 🍃"

name is "Riad"
age is 20

if name is "Riad" then
    say "hi " + name
end

repeat 3 times
    say "vibe check ✅"
end

to greet someone:
    say "hello " + someone
end

greet "Riad"

what is your name? -> your_name
say "nice to meet you " + your_name
```

## Use it

```bash
git clone https://github.com/riad185/chill-lang.git
cd chill-lang
make
./chill samples/hello.chill
```

That's it. Print, variables, math, if/else, loops, functions, input.

Made by riad. Stay chill ✌️🍃
