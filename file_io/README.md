# File I/O

This project introduces file input and output in C using system calls and file descriptors.

## Files

- `0-read_textfile.c` — reads a text file and prints it to standard output.
- `1-create_file.c` — creates a file and writes text to it.
- `2-append_text_to_file.c` — appends text to an existing file.
- `3-cp.c` — copies the contents of one file to another.
- `main.h` — header file containing function prototypes and required includes.

## Requirements

- Ubuntu 20.04 LTS
- GCC with flags `-Wall -Werror -Wextra -pedantic -std=gnu89`
- No more than five functions per source file
- Use only permitted standard library functions and system calls

## Compilation

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o file_io
```
