# chill

a coding language that reads like regular English. simpler than python. easier than almost anything.

```chill
say "hello world 🍃"

name is "Riad"
age is 20

if name is "Riad" then
    say "hi " + name
end

repeat 3 times
    say "vibe check passed ✅"
end

to greet someone:
    say "hello " + someone
end

greet "Riad"

what is your name? -> your_name
say "nice to meet you " + your_name
```

## what this is

chill is a tiny programming language. it's written in C, so there's no python, no node, no runtime to install — just compile it once and run `.chill` files.

the goal wasn't to replace python or build something "enterprise." it was to make a language that feels like writing notes to yourself.

## how to use it

```bash
git clone https://github.com/riad185/chill-lang.git
cd chill-lang
make
./chill samples/hello.chill
```

you'll be asked for your name. type something and hit enter.

## what it can do

- `say "hello"` — print stuff
- `name is "Riad"` — variables
- `+` `-` `*` `/` — math (text and numbers mix fine)
- `is` / `is not` / `<` `>` — comparisons
- `if ... then ... else ... end` — conditionals
- `repeat 3 times ... end` — loops
- `to greet someone: ... end` — functions
- `what is your name? -> n` — ask for input
- `# comments`

that's basically it.

## files

```
chill-lang/
├── chill.c         # the interpreter (C)
├── Makefile        # build it
├── index.html      # website
├── style.css
├── script.js
├── README.md       # this file
├── TUTORIAL.md     # walkthrough if you've never coded
├── LICENSE         # MIT
├── samples/
│   ├── hello.chill
│   └── math.chill
└── .github/workflows/
    ├── ci.yml      # tests on push
    └── pages.yml   # deploys the website
```

## license

MIT — do whatever you want with it.

made by riad. stay chill ✌️🍃
