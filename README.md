# fcsh 🖥️

A small Unix shell written in C, built to learn how processes work on Linux.

```console
$ ./fcsh
>> echo hello from fcsh > out.txt
>> cat out.txt
hello from fcsh
>> exit
```

## Features 📋

- Runs any program in your `PATH`, with arguments
- Output redirection with `>`
- Script mode: `./fcsh script.fcsh`
- Comments with `#`
- Exits with `exit` or `Ctrl+D`

## Build and run 🛠️

You need `gcc` and a Linux system.

```sh
git clone https://github.com/fcsalles/fcsh.git
cd fcsh
gcc fsch.c -o fsch
./fcsh
```

## Scripts 🪛

Write one command per line:

```sh
# script.fcsh
echo hello   # comments work here too
date > today.txt
cat today.txt
```

```sh
./fcsh script.fcsh
```

## How it works 📝

Each command goes through the same loop:

1. **Read** a line with `fgets`
2. **Split** it into arguments with `strtok`
3. **Fork** a child process
4. **Redirect** the child's output, if there is a `>`
5. **Exec** the program in the child with `execvp`, while the parent waits

## Limitations 🚫

- `>` needs a space on both sides
- Quotes are not supported, so `"a b"` is read as two arguments
- Up to 19 words per command, including the command itself

## Roadmap 📜

- [x] Run commands
- [x] Output redirection (`>`)
- [x] Scripts and comments
- [ ] `cd`
- [ ] Input redirection (`<`)
- [ ] Pipes (`|`)
- [ ] Signal handling (`Ctrl+C`)
- [ ] Background processes (`&`)
