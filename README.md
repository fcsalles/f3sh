# f3sh 🖥️

A small Unix shell written in C, built to learn how processes work on Linux.

```console
$ ./f3sh
>> echo hello from f3sh > out.txt
>> cat out.txt
hello from f3sh
>> exit
```

## Features 📋

- Runs any program in your `PATH`, with arguments
- Redirection:
  - `>` writes output to a file, replacing its contents
  - `>>` appends output to the end of a file
  - `<` reads input from a file
  - `2>` writes errors to a file
- Script mode: `./f3sh script.f3sh`
- Comments with `#`
- Exits with `exit` or `Ctrl+D`

## Build and run 🛠️

You need `gcc` and a Linux system.

```sh
git clone https://github.com/fcsalles/f3sh.git
cd f3sh
gcc f3sh.c -o f3sh
./f3sh
```

## Scripts 🪛

Write one command per line:

```sh
# script.f3sh
echo hello   # comments work here too
date > today.txt
cat today.txt
```

```sh
./f3sh script.f3sh
```

## How it works 📝

Each command goes through the same loop:

1. **Read** a line with `fgets`
2. **Split** it into arguments with `strtok`
3. **Fork** a child process
4. **Redirect** the child's input, output or errors, if there is a redirection symbol
5. **Exec** the program in the child with `execvp`, while the parent waits

## Limitations 🚫

- Redirection symbols need a space on both sides
- Arguments after a redirection are ignored, so in `sort < names.txt -r` the `-r` never reaches `sort`
- Quotes are not supported, so `"a b"` is read as two arguments
- Up to 19 words per command, including the command itself

## Roadmap 📜

- [x] Run commands
- [x] Output redirection (`>` and `>>`)
- [x] Input redirection (`<`)
- [x] Error redirection (`2>`)
- [x] Scripts and comments
- [ ] `cd`
- [ ] Pipes (`|`)
- [ ] Signal handling (`Ctrl+C`)
- [ ] Background processes (`&`)
