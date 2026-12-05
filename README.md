# `holbertonschool-printf` — Custom `_printf` Implementation in C

A team implementation of the standard C library `printf` function (`_printf`), written in **GNU89** and compliant with the **Betty** coding and documentation standards. This repository serves as both the project codebase and a step-by-step collaboration guide for our two-person team.

---

## Table of Contents

1. [Project Requirements & Constraints](#1-project-requirements--constraints)
2. [Repository Structure](#2-repository-structure)
3. [Compilation & Running Tests](#3-compilation--running-tests)
4. [Task Breakdown, Function & Variable Reference, and ISO 5807 Flowcharts](#4-task-breakdown-function--variable-reference-and-iso-5807-flowcharts)
   - [Task 0: Core Parser & Character/String Specifiers (`%c`, `%s`, `%%`)](#task-0-core-parser--characterstring-specifiers-c-s-)
   - [Task 1: Signed Decimal & Integer Specifiers (`%d`, `%i`)](#task-1-signed-decimal--integer-specifiers-d-i)
   - [Task 2: Custom Binary Specifier (`%b`)](#task-2-custom-binary-specifier-b)
   - [Task 3: Unsigned, Octal & Hexadecimal Specifiers (`%u`, `%o`, `%x`, `%X`)](#task-3-unsigned-octal--hexadecimal-specifiers-u-o-x-x)
5. [Shared Test Plan (`tests/main.c`)](#5-shared-test-plan-testsmainc)
6. [Two-Person Team Workflow & Branching Guide](#6-two-person-team-workflow--branching-guide)

---

## 1. Project Requirements & Constraints

* **Target Environment:** Ubuntu 20.04 LTS, compiled with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c`
* **Coding Style:** Strict **Betty** style (`betty-style.pl` and `betty-doc.pl`), max **5 functions per `.c` file**, **no global variables**, and every file ends with a newline.
* **Header File:** All prototypes are declared in the include-guarded `main.h` header.
* **Authorized Functions & Macros Only:** `write`, `malloc`, `free`, `va_start`, `va_end`, `va_copy`, `va_arg`.
* **Root Directory Rule:** Never place a `.c` file containing a `main()` function in the repository root; keep all test drivers inside `tests/`.

---

## 2. Repository Structure

```text
holbertonschool-printf/
├── README.md                              # Project documentation, flowcharts, test plan & team guide
├── main.h                                 # Include-guarded header with all function prototypes
├── _printf.c                              # _printf() parser loop & handle_specifier() dispatcher
├── print_char_str.c                       # Task 0 handlers: print_char(), print_string()
├── print_int.c                            # Task 1 handlers: print_int(), print_unsigned_digits()
├── print_binary.c                         # Task 2 handlers: print_binary(), print_binary_digits()
├── print_bases.c                          # Task 3 handlers: print_unsigned/octal/hex_lower/hex_upper/base_digits
├── tests/
│   └── main.c                             # Shared test harness comparing _printf against printf
└── flowcharts/
    ├── task0_printf_core.drawio           # Editable draw.io source for _printf & handle_specifier
    ├── task0_printf_core.svg              # Embedded flowchart for _printf & handle_specifier
    ├── task0_char_string.drawio           # Editable draw.io source for print_char & print_string
    ├── task0_char_string.svg              # Embedded flowchart for print_char & print_string
    ├── task1_int_handlers.drawio          # Editable draw.io source for print_int & print_unsigned_digits
    ├── task1_int_handlers.svg             # Embedded flowchart for print_int & print_unsigned_digits
    ├── task2_binary_handler.drawio        # Editable draw.io source for print_binary & print_binary_digits
    ├── task2_binary_handler.svg           # Embedded flowchart for print_binary & print_binary_digits
    ├── task3_base_handlers.drawio         # Editable draw.io source for base 8/10/16 handlers
    └── task3_base_handlers.svg            # Embedded flowchart for base 8/10/16 handlers
```

---

## 3. Compilation & Running Tests

### Compile & Run the Shared Test Suite
```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c tests/main.c -o tests/test_printf
./tests/test_printf
rm -f tests/test_printf
```

### Run Betty Style & Documentation Checks
```bash
betty main.h _printf.c print_char_str.c print_int.c print_binary.c print_bases.c
```

---

## 4. Task Breakdown, Function & Variable Reference, and ISO 5807 Flowcharts

Every function and variable name below matches `main.h`, the `.c` source files, and the ISO 5807 flowcharts in `flowcharts/`.

---

### Task 0: Core Parser & Character/String Specifiers (`%c`, `%s`, `%%`)

* **Prototype:** `int _printf(const char *format, ...);`
* **Files:** `_printf.c`, `print_char_str.c`
* **Behavior:**
  * Returns `-1` if `format == NULL` or if a lone trailing `'%'` appears at the end of `format`.
  * Writes literal characters directly via `write(1, &format[i], 1)`.
  * Dispatches `%c` (`print_char`), `%s` (`print_string`, printing `"(null)"` when `str == NULL`), and `%%` (writes a single `'%'`).
  * Prints `'%'` followed by `spec` (2 characters) for unrecognized specifiers.

| File | Function | Key Variables | Role |
| :--- | :--- | :--- | :--- |
| `_printf.c` | `int _printf(const char *format, ...)` | `args` (`va_list`), `i` (`int`), `total_printed` (`int`) | Validates `format`, iterates through characters, accumulates byte counts, and manages `va_start`/`va_end`. |
| `_printf.c` | `int handle_specifier(char spec, va_list args)` | `spec` (`char`), `args` (`va_list`), `buf[2]` (`char[]`) | Routes conversion characters (`c`, `s`, `%`, `d`, `i`, `b`, `u`, `o`, `x`, `X`) to their handler functions. |
| `print_char_str.c` | `int print_char(va_list args)` | `c` (`char`) | Extracts an `int` from `args`, casts to `char`, writes 1 byte to `stdout`, and returns `1`. |
| `print_char_str.c` | `int print_string(va_list args)` | `str` (`char *`), `len` (`int`) | Extracts `char *` from `args`, defaults `NULL` to `"(null)"`, computes `len`, writes `len` bytes, and returns `len`. |

#### Flowcharts — Task 0 (`_printf`, `handle_specifier`, `print_char`, `print_string`)

![_printf and handle_specifier Flowchart](flowcharts/task0_printf_core.svg)

![print_char and print_string Flowchart](flowcharts/task0_char_string.svg)

---

### Task 1: Signed Decimal & Integer Specifiers (`%d`, `%i`)

* **Specifiers:** `d`, `i`
* **File:** `print_int.c`
* **Behavior:**
  * Extracts a signed `int` via `va_arg(args, int)`.
  * Handles negative values safely—including `INT_MIN` (`-2147483648`)—by writing `'-'` and computing `mag = (unsigned int)(-(n + 1)) + 1u` so signed negation never overflows.

| File | Function | Key Variables | Role |
| :--- | :--- | :--- | :--- |
| `print_int.c` | `int print_int(va_list args)` | `n` (`int`), `mag` (`unsigned int`), `count` (`int`), `minus` (`char`) | Writes `'-'` when `n < 0`, converts `n` safely into `mag`, calls `print_unsigned_digits(mag)`, and returns `count`. |
| `print_int.c` | `int print_unsigned_digits(unsigned int num)` | `num` (`unsigned int`), `count` (`int`), `digit` (`char`) | Recursively prints base-10 digits of `num` from most-significant to least-significant digit. |

#### Flowchart — Task 1 (`print_int` & `print_unsigned_digits`)

![print_int and print_unsigned_digits Flowchart](flowcharts/task1_int_handlers.svg)

---

### Task 2: Custom Binary Specifier (`%b`)

* **Specifier:** `b` (converts an `unsigned int` argument to binary)
* **File:** `print_binary.c`
* **Behavior:**
  * Extracts `unsigned int num` via `va_arg(args, unsigned int)` and prints its base-2 representation without leading zeros (printing `'0'` when `num == 0`).

| File | Function | Key Variables | Role |
| :--- | :--- | :--- | :--- |
| `print_binary.c` | `int print_binary(va_list args)` | `num` (`unsigned int`) | Extracts `num` from `args` and returns `print_binary_digits(num)`. |
| `print_binary.c` | `int print_binary_digits(unsigned int num)` | `num` (`unsigned int`), `count` (`int`), `bit` (`char`) | Recursively divides `num` by `2` and writes each `'0'` or `'1'` bit to `stdout`. |

#### Flowchart — Task 2 (`print_binary` & `print_binary_digits`)

![print_binary and print_binary_digits Flowchart](flowcharts/task2_binary_handler.svg)

---

### Task 3: Unsigned, Octal & Hexadecimal Specifiers (`%u`, `%o`, `%x`, `%X`)

* **Specifiers:** `u` (base 10), `o` (base 8), `x` (base 16 lowercase), `X` (base 16 uppercase)
* **File:** `print_bases.c` (contains 5 functions total, respecting the 5-functions-per-file rule)
* **Behavior:**
  * Each wrapper extracts `unsigned int num` and delegates formatting to `print_base_digits(num, base, uppercase)`.

| File | Function | Key Variables | Role |
| :--- | :--- | :--- | :--- |
| `print_bases.c` | `int print_unsigned(va_list args)` | `num` (`unsigned int`) | Calls `print_base_digits(num, 10u, 0)` for `%u`. |
| `print_bases.c` | `int print_octal(va_list args)` | `num` (`unsigned int`) | Calls `print_base_digits(num, 8u, 0)` for `%o`. |
| `print_bases.c` | `int print_hex_lower(va_list args)` | `num` (`unsigned int`) | Calls `print_base_digits(num, 16u, 0)` for `%x` (`a`–`f`). |
| `print_bases.c` | `int print_hex_upper(va_list args)` | `num` (`unsigned int`) | Calls `print_base_digits(num, 16u, 1)` for `%X` (`A`–`F`). |
| `print_bases.c` | `int print_base_digits(unsigned int num, unsigned int base, int uppercase)` | `num`, `base`, `uppercase`, `count` (`int`), `ch` (`char`), `digits` (`const char *`) | Recursively formats `num` in base `8`, `10`, or `16` using the `digits` lookup table. |

#### Flowchart — Task 3 (`print_unsigned`, `print_octal`, `print_hex_lower`, `print_hex_upper`, `print_base_digits`)

![Task 3 Base Handlers Flowchart](flowcharts/task3_base_handlers.svg)

---

## 5. Shared Test Plan (`tests/main.c`)

Before merging any branch into `main`, both teammates must compile and run `tests/main.c` and verify that output and return counts match standard `printf`:

| Category | Test Case | Expected Output | Expected Return Count |
| :--- | :--- | :--- | :--- |
| **Plain text** | `_printf("Simple sentence.\n")` | `Simple sentence.\n` | `17` |
| **Char / String / `%`** | `_printf("Char:[%c] Str:[%s] Pct:[%%]\n", 'H', "Hello")` | `Char:[H] Str:[Hello] Pct:[%]\n` | `30` |
| **`NULL` string** | `_printf("Null str:[%s]\n", NULL)` | `Null str:[(null)]\n` | `17` |
| **Edge errors** | `_printf(NULL)` and `_printf("Trailing %")` | *(nothing written after trailing `%`)* | `-1` |
| **Signed integers** | `_printf("Ints:[%d, %i, %d, %i]\n", 0, -762534, INT_MAX, INT_MIN)` | `Ints:[0, -762534, 2147483647, -2147483648]\n` | `43` |
| **Binary (`%b`)** | `_printf("Binary 98:[%b] Binary 0:[%b]\n", 98, 0)` | `Binary 98:[1100010] Binary 0:[0]\n` | `33` |
| **Unsigned / Oct / Hex** | `_printf("Unsigned:[%u] Oct:[%o] Hex:[%x, %X]\n", ui, ui, ui, ui)` | Matches `printf` for `ui = (unsigned int)INT_MAX + 1024` | Exact match with `printf` |

---

## 6. Two-Person Team Workflow & Branching Guide

### 6.1 Division of Work (Team of Two)

* **Teammate 1 (Lead / Architecture & Review):**
  * Owns `main.h`, `README.md`, `flowcharts/`, `tests/main.c`, and `_printf.c` (`_printf` & `handle_specifier`).
  * Reviews pull requests, checks Betty compliance (`betty-style.pl` / `betty-doc.pl`), and merges verified feature branches into `main`.
* **Teammate 2 (Specifier Handlers):**
  * Implements the modular specifier handlers step by step on dedicated branches:
    1. `feat/task0-char-str` → `print_char` and `print_string` in `print_char_str.c`
    2. `feat/task1-int` → `print_int` and `print_unsigned_digits` in `print_int.c`
    3. `feat/task2-binary` → `print_binary` and `print_binary_digits` in `print_binary.c`
    4. `feat/task3-bases` → `print_unsigned`, `print_octal`, `print_hex_lower`, `print_hex_upper`, and `print_base_digits` in `print_bases.c`

### 6.2 Git Commands for Creating & Working on Branches

1. **Sync `main` and create a feature branch:**
   ```bash
   git checkout main
   git pull origin main
   git checkout -b feat/task0-char-str
   ```
2. **Compile, test, and run Betty before committing:**
   ```bash
   gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c tests/main.c -o tests/test_printf
   ./tests/test_printf
   rm -f tests/test_printf
   betty *.c main.h
   ```
3. **Commit and push the branch to GitHub:**
   ```bash
   git add print_char_str.c
   git commit -m "feat(task0): implement print_char and print_string"
   git push -u origin feat/task0-char-str
   ```
4. **Open a Pull Request on GitHub → Review → Merge into `main`**, then repeat from step 1 for `feat/task1-int`, `feat/task2-binary`, and `feat/task3-bases`.