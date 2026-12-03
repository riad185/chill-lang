# 🍃 chill

> **Chill** — a standalone, aesthetic, human-friendly coding language.  
> Simpler than Python. Easier than anything. Reads like natural English.

[![made with C](https://img.shields.io/badge/made%20with-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![license: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![platform: linux](https://img.shields.io/badge/platform-linux-lightgrey.svg)](https://github.com)
[![status: beta](https://img.shields.io/badge/status-beta-yellow.svg)](https://github.com)

```chill
say "hello world 🍃"

name is "Riad"
age is 20

if name is "Riad" then
    say "hi " + name + ", you are " + age + " years old"
else
    say "who are you?"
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

## ✨ Why Chill?

| | Chill | Python |
|---|---|---|
| Print | `say "hi"` | `print("hi")` |
| Variable | `name is "Riad"` | `name = "Riad"` |
| Function | `to greet x: ... end` | `def greet(x): ...` |
| Loop | `repeat 3 times ... end` | `for i in range(3): ...` |
| Input | `what is your name? -> n` | `n = input(...)` |
| Setup | none (just `.chill`) | indentation rules, colons |

No semicolons. No boilerplate. No indentation rules. Just write it like you'd say it.

## 🚀 Get Started

### Build

```bash
git clone https://github.com/YOUR_USERNAME/chill-lang.git
cd chill-lang
make
```

### Run a program

```bash
./chill samples/hello.chill
```

### Run the samples

```bash
make test
```

## 📖 Tutorial

See [`TUTORIAL.md`](TUTORIAL.md) for a full, beginner-friendly walkthrough.

## 🗂️ Project Layout

```
chill-lang/
├── chill.c          # the language interpreter (standalone C)
├── chill            # compiled binary (run `make`)
├── Makefile         # build / test / run
├── README.md        # this file
├── TUTORIAL.md      # full beginner tutorial
├── LICENSE          # MIT
├── .gitignore
└── samples/
    ├── hello.chill
    └── math.chill
```

## 🧠 Language Reference

### Print
```chill
say "hello"
say "you are " + age
```

### Variables
```chill
name is "Riad"
age is 20
pi is 3.14
```

### Math
`+ - * /` — text and numbers auto-convert:
```chill
say "age is " + age
```

### Comparisons
`is` `is not` `<` `>` `<=` `>=` `==` `!=`

### Conditionals
```chill
if mood is "good" then
    say "nice"
else
    say "stay chill"
end
```

### Loops
```chill
repeat 5 times
    say "vibe ✅"
end
```

### Functions
```chill
to greet person:
    say "hello " + person
end

greet "Riad"
```

### Input
```chill
what is your name? -> your_name
say "nice to meet you " + your_name
```

### Comments
```chill
# this is a comment
```

## 🤝 Contributing

Chill is small by design. Open an issue to suggest a feature, or send a PR.

1. Fork it
2. Make your change
3. `make test`
4. Submit a PR

## 📄 License

MIT — see [`LICENSE`](LICENSE).

---

Made with 🍃 by Riad. Stay chill ✌️
