# chill

A real, installable coding language written in C. Reads like English. Simpler than Python.

```chill
say "hello world 🍃"

name is "Riad"
age is 20

if name is "Riad" then
    say "hi " + name + ", you are " + age
end

repeat 3 times
    say "vibe check passed ✅"
end

to greet someone:
    say "hello " + someone + "! stay chill 🌿"
end

greet "Riad"

what is your name? -> your_name
say "nice to meet you " + your_name
```

## Install (runs on your device)

```bash
git clone https://github.com/riad185/chill-lang.git
cd chill-lang
make
./install.sh        # installs chill to /usr/local/bin (on your PATH)
```

Now run from anywhere:

```bash
chill file.chill
```

Or without installing:

```bash
make run
```

## What it can do

**Print & variables**
```chill
say "hello"
name is "Riad"
age is 20
say "hi " + name
```

**Math** `+ - * /` — text and numbers mix automatically

**Comparisons** `is` `is not` `<` `>` `<=` `>=` `==` `!=`

**Conditionals**
```chill
if mood is "good" then
    say "nice"
else
    say "stay chill"
end
```

**Loops**
```chill
repeat 5 times
    say "vibe ✅"
end
```

**Functions**
```chill
to greet someone:
    say "hello " + someone
end
greet "Riad"
```

**Input**
```chill
what is your name? -> n
say "hi " + n
```

**Lists**
```chill
nums is ""
append 10 to nums
append 20 to nums
say nums[0]
```

**System commands**
```chill
system "echo hello from the terminal"
```

**Files**
```chill
write "/tmp/note.txt" "hello from chill"
read "/tmp/note.txt" -> f
say f
```

**Comments** `# comment`

## Samples

- `samples/hello.chill` — basics
- `samples/features.chill` — math, if/else, loops, functions, lists, system, files, input

## License

MIT — do whatever you want with it.

Made by riad. Stay chill ✌️🍃
