# Simple Shell - Command Line Interpreter

A simple UNIX command line interpreter written in C, following the Betty coding style.

## Description

This project is a mini shell that replicates basic functionality of the Unix shell (`/bin/sh`). It reads commands from standard input, parses them, and executes them.

## Features

- Display a prompt and wait for user input
- Execute simple commands (single word commands)
- Handle command lines with arguments
- Handle the PATH to find executables
- Implement built-in commands: exit, env, cd, setenv, unsetenv
- Handle errors gracefully
- Handle end of file condition (Ctrl+D)
- Handle the command separator (;)
- Handle logical operators (&& and ||)
- Handle variable replacement ($? and $$)
- Handle comments (#)

## File Structure

```
.
|-- shell.h              # Main header file with prototypes and structs
|-- main.c               # Entry point - main loop
|-- shell_loop.c         # Core shell loop (read, parse, execute)
|-- input_handler.c      # Functions to read and handle input
|-- tokenizer.c          # Functions to tokenize/parse input
|-- executor.c           # Functions to execute commands
|-- path_handler.c       # Functions to handle PATH resolution
|-- builtins.c           # Built-in command implementations
|-- builtins_extra.c     # Additional built-in commands
|-- env_handler.c        # Environment variable handling
|-- string_utils.c       # String manipulation utilities
|-- memory_utils.c       # Memory management utilities
|-- error_handler.c      # Error handling and printing
|-- AUTHORS              # List of contributors
|-- man_1_simple_shell   # Man page for the shell
```

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

### Interactive Mode

```bash
$ ./hsh
($) /bin/ls
file1 file2 file3
($) exit
$
```

### Non-Interactive Mode

```bash
$ echo "/bin/ls" | ./hsh
file1 file2 file3
$
```

## Built-in Commands

| Command | Description |
|---------|-------------|
| exit [status] | Exit the shell with optional status code |
| env | Print the current environment |
| setenv VAR VALUE | Set an environment variable |
| unsetenv VAR | Remove an environment variable |
| cd [dir] | Change the current directory |

## Return Values

- 0: Success
- 1: General errors
- 2: Misuse of shell builtins
- 126: Command invoked cannot execute
- 127: Command not found
- 130: Script terminated by Ctrl+C



