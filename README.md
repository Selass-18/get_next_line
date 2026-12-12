*This project has been created as part of the 42 curriculum by idaitihy.*

# get_next_line

## Description

**get_next_line** is a C function that reads from a file descriptor and returns **one line at a time**:

```c
char *get_next_line(int fd);
```

Each call yields the next line from `fd`, **including `\n`** whenever a newline is present. Once EOF is reached—or if an error occurs—it returns `NULL`.

Example with a file containing `Bonjour\nSalut\nCoucou`:

| Call | Returned value |
|------|----------------|
| 1st  | `"Bonjour\n"` |
| 2nd  | `"Salut\n"` |
| 3rd  | `"Coucou"` (end of file, so no `\n`) |
| 4th  | `NULL` |

Mandatory part constraints:

- Permitted functions: only `read`, `malloc`, and `free`. `libft`, `lseek`, and global variables are not used.
- Each `read()` call attempts to read `BUFFER_SIZE` bytes, defined at compile time via `-D BUFFER_SIZE=n`. It must support any positive `BUFFER_SIZE` and compile cleanly even when the flag is omitted.
- Must handle regular files as well as standard input (`fd 0`).
- Deliverables: `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h`.

## Instructions

### Compilation

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

Passing `-D BUFFER_SIZE=42` sets the macro at compile time, equivalent to defining `BUFFER_SIZE` as `42` across the translation units.

If `-D BUFFER_SIZE=...` is not passed, the header supplies a fallback default (`42`). `main.c` is strictly for local testing and is excluded from the submission.

### Example of `main.c`

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

### Execution

```bash
./gnl                # reads from test.txt
./gnl < test.txt     # tests standard input via fd 0
```

Every non-`NULL` string returned by `get_next_line` is heap-allocated and must be freed by the caller.

## Algorithm: explanation and justification

### In short

`get_next_line` reads raw byte chunks from `fd` and slices out one complete line per call. Because `read()` fetches fixed-size blocks (`BUFFER_SIZE`) rather than line-delimited chunks, a single call can return part of a line, an entire line, or multiple lines together.

To carry leftover bytes across calls, the function stores unread characters in a **`static` pointer** (the stash). On a new call, it checks the existing stash first and only calls `read()` again when no `\n` is available yet.

Every call follows **three sequential stages**:

1. **Read** more bytes into the stash until `\n` appears or EOF is reached (`read_stash`).
2. **Extract** the leading line up to and including `\n` (`ft_extract_line`).
3. **Keep the rest** of the stash after that line for subsequent calls (`ft_keep_rest`).

### Where the memory lives

| Element | Where | Lifetime |
|---------|-------|----------|
| the pointer `stash` (`static`) | static data zone (BSS) | entire program execution |
| the text pointed to by `stash` | heap (`malloc`) | until explicitly freed |
| `buf` | heap (`malloc`) | single `get_next_line` call |
| the returned `line` | heap (`malloc`) | until freed by the caller |

The `static` pointer itself is zero-initialized at startup without dynamic allocation; only the character buffers it references live on the heap and require manual lifetime management.

### Function by function

#### `get_next_line(int fd)`

1. **Validate inputs early**: verify `fd >= 0`, `BUFFER_SIZE > 0`, and `BUFFER_SIZE != (size_t)-1` before allocating anything. Return `NULL` otherwise.
  - A zero or negative `BUFFER_SIZE` is invalid (`read(..., 0)` returns `0`, which mimics EOF).
  - Rejecting `(size_t)-1` (`SIZE_MAX`) prevents `(size_t)BUFFER_SIZE + 1` from wrapping around to `0`, which could yield `malloc(0)` followed by an oversized `read()`. With `SIZE_MAX - 1`, `BUFFER_SIZE + 1` stays within `size_t` and `malloc` cleanly fails if out of memory.
2. **Allocate `buf`** with `malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1))`—`BUFFER_SIZE` bytes for incoming data plus one byte for `'\0'`. Putting `buf` on the heap avoids stack overflow when `BUFFER_SIZE` is very large (e.g., `10000000`). If allocation fails, free the stash and return `NULL`.
  - Casting `BUFFER_SIZE` to `size_t` **before** adding `1` prevents signed `int` overflow when `BUFFER_SIZE` is `INT_MAX` (`2147483647`). Multiplying by `sizeof(char)` later would not prevent an earlier `int` addition overflow.
3. **Accumulate data**: call `stash = read_stash(fd, stash, buf)`.
4. **Release `buf`**: free the temporary read buffer on every exit path.
5. **Handle EOF or empty state**: if `stash` is `NULL` or `stash[0] == '\0'`, free the stash, reset it to `NULL`, and return `NULL`. Checking `stash != NULL` first avoids a `NULL` dereference.
6. **Extract a line**: call `line = ft_extract_line(stash)`. If allocation fails, free the stash and return `NULL`.
7. **Trim the stash**:
  - Record `has_rest` (whether characters remain after the extracted line) **before** `ft_keep_rest` frees the old stash.
  - Assign `stash = ft_keep_rest(stash)`.
  - If `ft_keep_rest` returns `NULL` while `has_rest` is true, a `malloc` failed mid-update: free `line` and return `NULL` so the remaining buffered data is not silently lost.
8. **Return `line`**.

`static char *stash;` is left without an explicit `= NULL` assignment statement so it is initialized once at program startup rather than reset on every call.

#### `read_stash(int fd, char *stash, char *buf)`

1. Initialize `ret = 1` to enter the loop.
2. **Loop** `while (!ft_strchr_gnl(stash) && ret > 0)`: continue reading until a newline is present in `stash` or `read()` hits EOF (`0`). Without `ret > 0`, a file lacking a trailing `\n` would loop endlessly.
3. Call `ret = read(fd, buf, BUFFER_SIZE)` to get the actual byte count read.
4. On `ret < 0` (`read` error): free the stash and return `NULL` (`buf` is freed by `get_next_line`).
5. Null-terminate with `buf[ret] = '\0'` right after the newly read bytes so stale bytes from earlier reads are ignored.
6. Append via `stash = ft_strjoin_gnl(stash, buf)`. If it returns `NULL`, the previous stash was already freed inside `ft_strjoin_gnl`, so return `NULL`.
7. Return `stash` once the loop finishes.

Only `read() == 0` signals EOF; pipes, sockets, or standard input may legitimately return fewer bytes than `BUFFER_SIZE` across multiple calls.

#### `free_stash(char **stash)`

1. `free(*stash)` releases the allocated buffer.
2. `*stash = NULL` clears the caller's pointer.
3. Returns `NULL`, allowing `return (free_stash(&stash));`.

Passing `&stash` (`char **`) ensures the actual static pointer is updated to `NULL` rather than modifying a local copy and risking a double `free` later.

#### `ft_strlen_gnl(char *str)`

1. Return `0` if `str` is `NULL`.
2. Advance an index `i` until `str[i] == '\0'`.
3. Return `i` (excluding the null terminator).

#### `ft_strchr_gnl(char *str)`

1. Return `0` if `str` is `NULL`.
2. Scan `str` and return `1` as soon as `'\n'` is found.
3. Return `0` if no `'\n'` exists before `'\0'`.

#### `ft_strjoin_gnl(char *dst, char *buf)`

1. Allocate `len(dst) + len(buf) + 1` bytes for the combined string and trailing `'\0'`.
2. If `malloc` fails, `free(dst)` and return `NULL` to avoid leaking the prior stash.
3. Copy `dst` first (`while (dst && dst[i])`), checking `dst` before `dst[i]` since `dst` starts as `NULL`.
4. Copy `buf` immediately after `dst`.
5. Append `'\0'` at the end.
6. Free the old `dst` buffer and return the newly allocated string.

#### `ft_extract_line(char *stash)`

1. Count characters in `stash` up to `'\n'` or `'\0'`.
2. Increment the count once more if stopped on `'\n'` so the newline is included.
3. Allocate `len + 1` bytes (returning `NULL` on failure).
4. Copy `len` characters and terminate with `'\0'`.

If the final line has no `\n`, stopping at `'\0'` captures the remainder of the file cleanly.

#### `ft_keep_rest(char *stash)`

1. Advance past `'\n'` (if `stash[i] == '\n'`, increment `i`) so the newline is not duplicated at the start of the next line.
2. Default `rest = NULL`.
3. If `stash[i] != '\0'`, allocate `len(stash) - i + 1` bytes and copy the remaining bytes plus `'\0'`.
4. Free the old `stash`.
5. Return `rest` (`NULL` either when nothing remains or when `malloc` fails; `get_next_line` distinguishes them using `has_rest`).

### Worked example

Input: `Salut\nHi\n` with `BUFFER_SIZE=4` (reads yield `"Salu"`, `"t\nHi"`, and `"\n"`).

| Call | What happens | `stash` at the end |
|------|--------------|--------------------|
| 1st | Reads `"Salu"` (no `\n`), then `"t\nHi"` -> stash is `"Salut\nHi"`. Extracts `"Salut\n"`, keeps `"Hi"`. **Returns `"Salut\n"`.** | `"Hi"` |
| 2nd | `"Hi"` has no `\n`, so reads `"\n"` -> stash is `"Hi\n"`. Extracts `"Hi\n"`, nothing remains (`has_rest` is false). **Returns `"Hi\n"`.** | `NULL` |
| 3rd | `read()` returns `0`, joined result is `""` (empty). **Returns `NULL`.** | `NULL` |

Checking for an empty stash in `get_next_line` prevents returning `""` repeatedly once the file is exhausted.

### Cases handled

| Case | Behaviour |
|------|-----------|
| invalid `fd` (`-1`, closed, a directory) | `NULL`, no leak |
| `BUFFER_SIZE <= 0` | `NULL` |
| `BUFFER_SIZE == INT_MAX` | works, no `int` overflow, `malloc` size computed in `size_t` |
| `BUFFER_SIZE == SIZE_MAX` | `NULL` (avoids the overflow of `BUFFER_SIZE + 1`) |
| `BUFFER_SIZE == SIZE_MAX - 1` | `malloc` fails, `NULL`, no leak |
| empty file | `NULL` at the first call |
| last line without `\n` | returned without `\n`, then `NULL` |
| `BUFFER_SIZE` very small (1) or very large (10000000) | works |
| standard input / pipe (partial reads) | works, only `read() == 0` means end |
| `read()` error (`-1`) | stash freed, `NULL` |
| `malloc` failure | everything allocated is freed, `NULL` |
| `malloc` failure inside `ft_keep_rest` | line freed, stash is `NULL`, `NULL` returned |

### Why this algorithm

Keeping a single buffer per stream rather than building a linked list of nodes has three main advantages:

- **Simplicity**: only one stash pointer to reason about, with compact single-purpose helpers.
- **Fewer allocations**: a single consolidated string reduces heap fragmentation and `malloc`/`free` pairs.
- **Straightforward bonus**: scaling to multiple file descriptors only requires an array of stashes.

The trade-off is quadratic copying ($O(n^2)$) on very long lines because `ft_strjoin_gnl` copies the accumulated stash on each read. For typical line lengths and buffer sizes this is negligible, though a chunked list is an alternative if extreme line lengths with tiny `BUFFER_SIZE` become a bottleneck.

## Bonus

The bonus extends `get_next_line` to track **multiple open file descriptors simultaneously**, preserving each descriptor's reading offset as calls alternate between them.

Bonus files: `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h`.

Bonus constraint: use only **one** `static` variable.

### What changes compared to the mandatory part

Instead of a single `static char *stash`, the bonus declares a static array indexed by file descriptor:

```c
static char	*stash[FD_MAX];
```

Each `stash[fd]` stores unread data for that specific descriptor. The underlying helpers (`read_stash`, `ft_extract_line`, `ft_keep_rest`, and string utilities) operate on `stash[fd]` without structural changes, while keeping the `BUFFER_SIZE` guards and `has_rest` check.

### Size of the array: `FD_MAX`

`FD_MAX` defaults to `1024` inside `get_next_line_bonus.h` guarded by `#ifndef`, allowing overrides via `-D FD_MAX=n`. At the default size, the static pointer array occupies roughly 8 KB in BSS and performs no heap allocations on its own.

### Protection of the array and of `BUFFER_SIZE`

Input validation runs before any array lookup or allocation:

```c
if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0 || BUFFER_SIZE == (size_t)-1)
	return (NULL);
```

- `fd >= FD_MAX` prevents out-of-bounds indexing since valid indices run from `0` to `FD_MAX - 1`.
- `BUFFER_SIZE <= 0` blocks zero and negative sizes.
- `BUFFER_SIZE == (size_t)-1` prevents `BUFFER_SIZE + 1` from overflowing.

### Bonus cases handled

| Case | Behaviour |
|------|-----------|
| alternating calls on 2 or more `fd` | each `fd` keeps its own position |
| one `fd` reaches the end, the others continue | only `stash[fd]` is freed and set to `NULL` |
| `fd < 0` or `fd >= FD_MAX` | `NULL`, no access to the array |
| `BUFFER_SIZE == INT_MAX` | works, no `int` overflow |
| `BUFFER_SIZE == SIZE_MAX` | `NULL`, no overflow |
| `malloc` failure inside `ft_keep_rest` | line freed, `stash[fd]` is `NULL`, `NULL` returned |
| standard input mixed with files | works, `fd` 0 has its own slot |

### Compilation

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
	get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

## Technical choices

- Default `BUFFER_SIZE` (`42`) is guarded with `#ifndef` in the header so `-D BUFFER_SIZE=n` always takes precedence.
- `buf` is heap-allocated rather than stack-allocated so large `BUFFER_SIZE` values do not blow the call stack.
- Allocation sizes use `(size_t)BUFFER_SIZE + 1` to avoid signed `int` overflow when `BUFFER_SIZE` equals `INT_MAX`.
- `BUFFER_SIZE` is checked before use and `(size_t)-1` is rejected so `BUFFER_SIZE + 1` never wraps around to `0`.
- Persistent pointers (`stash` / `stash[fd]`) are set to `NULL` right after `free` to prevent dangling pointers or double frees.
- Allocation failures clean up owned memory and return `NULL`, with `has_rest` separating a failed `malloc` in `ft_keep_rest` from normal EOF cleanup.

## Testing

Checklist of test scenarios:

- compile both with and without `-D BUFFER_SIZE`;
- test `BUFFER_SIZE` values such as `1`, `2`, `3`, `4`, `7`, `42`, `1000`, `9999`, `10000000`, and `2147483647` (`INT_MAX`);
- test boundary/invalid values: `0`, `-5`, `18446744073709551614` (`SIZE_MAX - 1`), and `18446744073709551615` (`SIZE_MAX`);
- test empty files, single-character files, newline-only files, blank lines, files ending with `\n`, files without trailing `\n`, and long lines;
- test `stdin` redirection (`./gnl < file`) and piped inputs;
- test invalid descriptors (`-1`, closed `fd`, directory `fd`);
- test bonus multi-fd interleaving and `FD_MAX` boundary checks;
- verify memory safety with `-fsanitize=address` and `valgrind`, and diff output against source files using `cmp`.

## Resources

- Linux man pages: `open(2)`, `read(2)`, `close(2)`, `malloc(3)`, `free(3)`, `mmap(2)`, `brk(2)`.
- GNU C Library manual, memory allocation section.
- *The C Programming Language* (Kernighan & Ritchie) on pointers, strings, `static` storage duration, and integer conversions.
- AddressSanitizer and Valgrind documentation for leak and memory error checks.
- The 42 `get_next_line` project subject.

### How AI was used

An AI assistant was used during this project to clarify concepts, walk through edge cases, and review explanations around memory management and static storage.