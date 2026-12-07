*This project has been created as part of the 42 curriculum by ael-hair.*

# get_next_line

## Description

**get_next_line** is a C function that returns, one call at a time, the next line
read from a file descriptor.

```c
char *get_next_line(int fd);
```

- Each call returns the next line, **including the trailing `\n`**, except for the
  last line of a file that does not end with a newline.
- It returns `NULL` when there is nothing left to read, or when an error occurs.
- It works on regular files, standard input, pipes, and any other readable file descriptor.
- The size of the `read()` buffer is set at compile time with `-D BUFFER_SIZE=n`
  (default: `42` if the flag is not given).

The goal of the project is to learn about **static variables** (data that persists
between calls), **file descriptors**, `read()`, and careful **dynamic memory
management** (no leaks, no double frees).

### Files

| File | Role |
|------|------|
| `get_next_line.c` | `get_next_line()` and its main helpers (`fill`, `extract`, `trim`) |
| `get_next_line_utils.c` | String helpers: `ft_strlen`, `ft_strchr`, `ft_strjoin` |
| `get_next_line.h` | Prototypes and the default `BUFFER_SIZE` |

### Constraints respected

- Only `read`, `malloc` and `free` are used.
- No `libft`, no `lseek()`, no global variables.
- Compiled with `-Wall -Wextra -Werror`, and written according to the Norm.

## Instructions

### Compilation

With a custom buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

Without the flag (the default value from `get_next_line.h` is used):

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Usage example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(int argc, char **argv)
{
    int     fd;
    char    *line;

    if (argc != 2)
        return (1);
    fd = open(argv[1], O_RDONLY);
    if (fd < 0)
        return (1);
    line = get_next_line(fd);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

Reading from standard input also works:

```bash
./gnl /dev/stdin
```

### Testing suggestions

Try several values of `BUFFER_SIZE` (`1`, `2`, `42`, `9999`, `10000000`) and several
kinds of input: empty file, file with only `\n`, file without a final newline, very
long lines, many short lines, standard input, an invalid fd, and a closed fd.
Check for leaks with `valgrind --leak-check=full`.

## Algorithm

The function keeps what it has read but not yet returned in a **static string**
called the *stash*. Because it is `static`, it survives between calls, which is
what lets the next call continue exactly where the previous one stopped.

Each call to `get_next_line(fd)` does three steps:

1. **`fill`** – While the stash does not contain a `'\n'` and `read()` has not
   reached the end of the file, read `BUFFER_SIZE` bytes into a temporary buffer,
   terminate it with `'\0'`, and append it to the stash (`ft_strjoin`).
2. **`extract`** – Copy from the start of the stash up to and including the first
   `'\n'` (or up to the end of the string if there is none) into a newly
   allocated string. This is the line that is returned.
3. **`trim`** – Replace the stash with whatever follows the returned line. If
   nothing follows, free the stash and set it to `NULL`.

### Why this approach

- **Reads as little as possible.** The loop stops as soon as a newline is in the
  stash, so the file is never read entirely in advance, as the subject requires.
- **Independent of `BUFFER_SIZE`.** A line can be shorter or longer than the
  buffer: if it is longer, the loop simply reads several chunks; if it is shorter,
  the extra bytes stay in the stash for the next call. This is why it works with
  `1` as well as with very large values.
- **Only one static variable and no globals.** The state lives in a single
  `static char *`.
- **Simple memory ownership.** Every allocation has one clear owner. The buffer
  is freed at the end of `fill`, the returned line belongs to the caller, and the
  stash is freed as soon as it becomes empty or when an error occurs.
- **Trade-off.** Joining strings creates a new copy of the stash at each read,
  which costs more on extremely long lines read with a very small `BUFFER_SIZE`.
  It was kept for its simplicity and readability.

## Resources

### References

- `man 2 read`, `man 3 malloc`, `man 3 free`
- The C language documentation on the `static` storage class and on storage
  duration
- The 42 Norm and the get_next_line subject
- Valgrind documentation (memory error and leak detection)

### Use of AI

The implementation of the function was written by the author. AI (Claude) was
used as a support tool for:

- reviewing the code for potential memory leaks, dangling pointers and Norm issues;
- explaining the logic of the code to double-check my understanding before the defense;
- drafting this README.

All of the content was read, verified and understood by the author.
