# 📖 Chill Tutorial

A gentle, step-by-step introduction to Chill. No prior coding needed.

---

## Lesson 1 — Your first program

Create a file called `first.chill`:

```chill
say "hello world 🍃"
```

Run it:

```bash
./chill first.chill
```

**Output:**
```
hello world 🍃
```

`say` prints whatever follows it.

---

## Lesson 2 — Variables

Variables store values. Use `is` to assign:

```chill
name is "Riad"
age is 20

say name
say age
```

**Output:**
```
Riad
20
```

You can combine text and variables with `+` (Chill auto-converts numbers to text):

```chill
say "hi " + name + ", you are " + age
```

**Output:**
```
hi Riad, you are 20
```

---

## Lesson 3 — Math

```chill
a is 10
b is 5

say a + b
say a - b
say a * b
say a / b
```

**Output:**
```
15
5
50
2
```

---

## Lesson 4 — Comparisons & Conditionals

Use `is` to check equality:

```chill
mood is "good"

if mood is "good" then
    say "nice vibe"
else
    say "stay chill"
end
```

**Output:**
```
nice vibe
```

You can also use `<` `>` `<=` `>=` `is not` `==` `!=`.

---

## Lesson 5 — Loops

`repeat` runs a block N times:

```chill
repeat 3 times
    say "vibe check... passed ✅"
end
```

**Output:**
```
vibe check... passed ✅
vibe check... passed ✅
vibe check... passed ✅
```

---

## Lesson 6 — Functions

Define a function with `to`, give it parameters, end with `end`:

```chill
to greet someone:
    say "hello " + someone + "! stay chill 🌿"
end

greet "Riad"
greet "Ada"
```

**Output:**
```
hello Riad! stay chill 🌿
hello Ada! stay chill 🌿
```

---

## Lesson 7 — Input (talk to the user)

`what` asks the user for text and stores it in a variable:

```chill
what is your name? -> your_name
say "nice to meet you " + your_name
```

When you run it, the program waits for you to type something and press Enter.

---

## Lesson 8 — Comments

Lines starting with `#` are ignored:

```chill
# this whole line is a comment
say "this runs"   # inline comment too
```

---

## 🎯 Putting it all together

`samples/hello.chill`:

```chill
say "hello world 🍃"

name is "Riad"
age is 20

if name is "Riad" then
    say "hi " + name + ", you are " + age + " years old"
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

say "all good. stay chill ✌️"
```

Run with input:

```bash
printf 'Riad\n' | ./chill samples/hello.chill
```

---

## ✅ You're ready

- Write `.chill` files with any text editor.
- Build once: `make`
- Run anytime: `./chill file.chill`
- Read the language reference in [`README.md`](README.md).

Stay chill ✌️🍃
