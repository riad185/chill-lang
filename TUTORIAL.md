# chill tutorial

if you've never coded before, start here. if you have, this will take like five minutes.

chill reads like English. that's the whole point.

## lesson 1: saying things

make a file called `first.chill`:

```chill
say "hello world 🍃"
```

run it:

```bash
./chill first.chill
```

`say` just prints what comes after it. easy.

## lesson 2: variables

```chill
name is "Riad"
age is 20

say name
say age
```

`is` is how you assign things. no equals signs, no weird symbols.

you can stick text and numbers together with `+`:

```chill
say "hi " + name + ", you are " + age
```

## lesson 3: math

```chill
a is 10
b is 5

say a + b
say a - b
say a * b
say a / b
```

## lesson 4: if / else

```chill
mood is "good"

if mood is "good" then
    say "nice vibe"
else
    say "stay chill"
end
```

you can also use `is not`, `<`, `>`, `<=`, `>=`.

## lesson 5: loops

```chill
repeat 3 times
    say "vibe check... passed ✅"
end
```

## lesson 6: functions

```chill
to greet someone:
    say "hello " + someone + "! stay chill 🌿"
end

greet "Riad"
greet "Ada"
```

`to` starts a function, `end` finishes it.

## lesson 7: asking the user stuff

```chill
what is your name? -> your_name
say "nice to meet you " + your_name
```

the program will pause and wait for you to type something.

## lesson 8: comments

```chill
# this line is ignored by the computer
say "this part runs"
```

## all together

`samples/hello.chill` puts it together. run it with:

```bash
printf 'Riad\n' | ./chill samples/hello.chill
```

## that's it

write `.chill` files in any text editor, build once with `make`, and run them with `./chill file.chill`.

if something breaks or you want something added, open an issue on github.

stay chill ✌️🍃
