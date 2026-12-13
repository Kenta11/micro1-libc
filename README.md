# C library for MICRO-1

A small C library for [lcc-micro1](https://github.com/Kenta11/lcc-micro1).

## Build

```console
$ make
$ make install PREFIX=$HOME/.local
```

This needs `m1cc` in `PATH`. Use the same `PREFIX` as the compiler.

## Contents

| Header     | Functions                                            |
| ---------- | ---------------------------------------------------- |
| `ctype.h`  | `isalnum`, `isalpha`, `isdigit`, `islower`, `isspace`, `isupper`, `isxdigit`, `tolower`, `toupper` |
| `stdio.h`  | `putchar`, `getchar`, `puts`, `printf`               |
| `stdlib.h` | `exit`                                               |
| `string.h` | `strlen`, `strcmp`, `strcpy`, `memcpy`, `memset`     |

`printf` supports `%d %u %x %c %s %%`, the `l` modifier, a field width and the `0` flag.

`crt0.s`, `putchar.s`, `getchar.s` and `exit.s` are for running without an operating system.
They use the line printer and the card reader.
The card reader has no end of file, so `getchar` returns `EOF` when it reads a NUL character.

## Test

```console
$ M1SIM=path/to/m1sim MICROONE=path/to/MICROONE.O make check
```

## License

Licensed under either of

* Apache License, Version 2.0 ([LICENSE-APACHE](LICENSE-APACHE))
* MIT license ([LICENSE-MIT](LICENSE-MIT))

at your option.
