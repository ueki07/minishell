# minishell

A small UNIX-like shell implemented in C as a learning / project exercise. Implements basic tokenization, variable expansion, heredoc support, builtin commands and command execution with support for pipelines and redirections.

## Features
- Tokenization with quote handling and environment variable expansion
- Builtin commands: cd, echo, env, exit, export, pwd, unset
- Heredoc support with expansion
- Command execution with pipes and redirections
- Uses GNU Readline for input editing

## Requirements
- POSIX environment (Linux)
- C compiler (cc / gcc / clang)
- make
- readline development headers (e.g. libreadline-dev on Debian/Ubuntu)

## Build
From the project root:
```bash
make
```
This produces the executable `minishell`.

Clean build artifacts:
```bash
make clean
make fclean
make re
```

## Run
Start the shell:
```bash
./minishell
```
Type commands as you would in a standard shell. Use Ctrl-D or `exit` to quit.

## Project layout
- builtins/        — implementations of shell builtin commands
- exec/            — execution helpers, builtin dispatch, heredoc handling
- tokenization/    — lexer, token parsing, variable expansion, quote handling
- sources/         — utility functions, main program, memory helpers
- includes/        — public headers (minishell.h)
- Makefile         — build rules
- README.md        — this file

## Notes
- Linked with `-lreadline`. Ensure the readline library and headers are installed before building.
- This project is intended for learning and may not cover all edge cases or match behavior of production shells.