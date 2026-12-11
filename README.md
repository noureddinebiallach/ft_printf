*This project has been created as part of the 42 curriculum by nbiallac.*

# ft_printf

## Description

`ft_printf` is a partial reimplementation of the C library function `printf()`.
The goal is to learn how variadic functions work and to write well-structured,
extensible code. The result is a static library, `libftprintf.a`.

```c
int ft_printf(const char *format, ...);
```

It writes to standard output and returns the number of characters printed,
or `-1` on error. It does not implement the buffering of the original `printf()`.

| Conversion | Output |
|------------|--------|
| `%c` | A single character |
| `%s` | A string (`(null)` for a `NULL` pointer) |
| `%p` | A pointer in hexadecimal with a `0x` prefix (`(nil)` for `NULL`) |
| `%d`, `%i` | A signed decimal integer |
| `%u` | An unsigned decimal integer |
| `%x` | An unsigned hexadecimal integer, lowercase |
| `%X` | An unsigned hexadecimal integer, uppercase |
| `%%` | A percent sign |

The bonus flags and field width are not implemented.

## Instructions

### Compilation

```sh
make          # build libftprintf.a
make clean    # remove object files
make fclean   # remove object files and the library
make re       # rebuild everything
```

### Usage

Include the header in your program:

```c
#include "ft_printf.h"

int	main(void)
{
	ft_printf("%s is %d years old (0x%X)\n", "Alex", 20, 20);
	return (0);
}
```

Then compile it with the library:

```sh
cc -Wall -Wextra -Werror main.c libftprintf.a
./a.out
```

## Algorithm and data structure

### Parsing

`ft_printf` reads the format string once, from left to right. An ordinary
character is written directly. After a `%`, the next character is passed to a
dispatcher (`check_typ`), which takes the matching argument with `va_arg` and
calls the function for that conversion. Each function returns the number of
characters it wrote, and `ft_printf` adds them up.

This single pass takes time proportional to the length of the output. An
`if` / `else if` chain is enough for nine conversions and is easy to read.
Adding a conversion means adding one branch and, if needed, one function.

### Variadic arguments

The arguments are read through a `va_list`, started with `va_start` and released
with `va_end`. A pointer to it is passed to the helper functions, so that every
`va_arg` call advances the same list.

### Number conversion

- **Hexadecimal (`ft_puthex`)** and **unsigned decimal (`ft_unsigned_n`)** use
  recursion: the function first prints `n / base`, then the digit `n % base`.
  The digits come out in the correct order without a buffer. The recursion is
  shallow (at most 16 levels for hexadecimal, 10 for unsigned decimal).
- **Signed decimal (`ft_putnbr`)** stores the digits in a local array of 10
  characters, from least to most significant, then prints the array backwards.
  The value is first copied into a `long`, so that `INT_MIN` can be negated
  without overflow where `long` is 64 bits.
- **Pointers (`%p`)** are converted to `unsigned long` and printed with
  `ft_puthex`. This assumes `unsigned long` is as wide as a pointer, as on
  64-bit Linux.

### Data structures

No dynamic data structure is needed. The program uses the format string, the
`va_list`, constant strings as digit tables, and one small array on the stack.
Nothing is allocated with `malloc`, so there is no memory to free.

### Error handling

If `write` returns `-1`, the error is passed up to `ft_printf`, which calls
`va_end` and returns `-1`. It also returns `-1` for a `NULL` format, an unknown
conversion, or a `%` at the end of the string.

## Resources

- `man 3 printf`: format conversions and return value
- `man 3 stdarg`: `va_start`, `va_arg`, `va_copy`, `va_end`
- `man 2 write`: the system call used for output
- `man 1 ar`: creating static libraries
- [GNU Make manual](https://www.gnu.org/software/make/manual/)
- [cppreference: variadic functions](https://en.cppreference.com/w/c/variadic)

### Use of AI

Claude (by Anthropic) was used for:

- reviewing the source code and Makefile;
- suggesting final checks and topics to prepare for the defense;
