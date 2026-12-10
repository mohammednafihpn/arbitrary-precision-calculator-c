# Arbitrary Precision Calculator (APC) in C

A command-line arbitrary-precision arithmetic engine written in C from scratch using **Doubly Linked Lists**. Built to perform exact mathematical operations on signed integers exceeding standard 64-bit (`unsigned long long`) hardware limits without precision loss or integer overflow.

---

## Project Overview

Standard C primitive types (`int`, `long long`) are bounded by fixed bit widths (typically 32-bit or 64-bit), causing silent overflow on large-number computations. This project implements a dynamic Abstract Data Type (ADT) where each decimal digit is stored as a node in a doubly linked list, enabling bidirectional traversal (MSB-to-LSB for magnitude comparison and printing, LSB-to-MSB for carry/borrow propagation) and deterministic manual heap management.

---

## Key Features & Edge-Case Validations
* **Unbounded Signed Arithmetic:** Supports addition (`+`), subtraction (`-`), multiplication (`x` / `X`), and division (`/`) across arbitrary-length positive and negative operands.
* **Sign-Aware Operation Routing:** Evaluates operand sign combinations (`+`/`+`, `-`/`-`, `+`/`-`, `-`/`+`) prior to execution and routes to magnitude-ordered addition or subtraction routines.
* **High-Precision Division:** Computes exact integer quotients alongside multi-digit decimal remainders (up to 20–30 decimal places) via iterative remainder scaling.
* **Strict Input & Edge-Case Validation:**
  * Rejects malformed CLI argument counts, invalid operators, and non-numeric operand characters (`cla_validation`).
  * Detects and halts division by zero (`Error: Division by zero`) before list allocation loops.
  * Handles zero numerators (`0 / N = 0`), zero multiplicands (`N x 0 = 0` without negative sign artifacts), and equal-magnitude subtraction (`N - N = 0`).
  * Automatically strips redundant leading zeros (`00042` $\rightarrow$ `42`) via `remove_pre_zeros()` prior to computation and after borrow operations.
* **Deterministic Heap Lifecycle:** Every intermediate partial product, working dividend copy, and subtraction node chain is explicitly freed via `delete_list()` after each stage and prior to exit.

---

## Core Data Structures & Algorithms Used
* **Doubly Linked List (`struct node`):** Stores individual base-10 digits (`0–9`) with `prev` and `next` pointers for $O(1)$ head/tail insertion (`insert_first`, `insert_last`) and bidirectional traversal.
* **Addition (`add.c`):** Traverses simultaneously from `tail1` and `tail2` toward `head`, summing digits with carry propagation and prepending result nodes via `insert_first()`.
* **Subtraction (`sub.c`):** Compares operand magnitudes in $O(N)$ time using list length (`list_len`) and MSD-to-LSD digit comparison (`compare_list()`), subtracts the smaller magnitude from the larger with borrow propagation, and strips leading zeros.
* **Multiplication (`mul.c`):** Implements grade-school partial-product multiplication—iterating through multiplier digits from LSB to MSB, appending positional zeros via `insert_last()`, and accumulating partial sums using `addition()`.
* **Division (`div.c`):** Duplicates the dividend via `copy_list()` to preserve original inputs, performs repeated subtraction against the divisor while `dividend >= divisor` to compute the integer quotient, and scales non-zero remainders by 10 per iteration to extract decimal digits.

---

## Time & Space Complexity Analysis

Where $N$ and $M$ represent the number of decimal digits in Operand 1 and Operand 2 respectively:

| Operation | Time Complexity | Space Complexity | Implementation Notes |
| :--- | :--- | :--- | :--- |
| **List Creation (`create_list`)** | $O(N)$ | $O(N)$ | Single pass parsing ASCII digits via $O(1)$ `insert_last()` |
| **Magnitude Compare (`compare_list`)** | $O(N)$ | $O(1)$ | Compares node counts first, then MSD-to-LSD digits |
| **Addition (`addition`)** | $O(\max(N, M))$ | $O(\max(N, M))$ | Simultaneous tail-to-head traversal with carry propagation |
| **Subtraction (`subtraction`)** | $O(\max(N, M))$ | $O(\max(N, M))$ | Magnitude-ordered borrow traversal + leading-zero cleanup |
| **Multiplication (`multiplication`)** | $O(N \times M)$ | $O(N + M)$ | Partial product generation per multiplier digit with positional shifts |
| **Division (`division`)** | $O(Q \times N)$ | $O(N)$ | Iterative magnitude comparison and repeated subtraction ($Q$ = quotient value) |

---

## File Architecture Tree

```text
arbitrary-precision-calculator-c/
├── apc.h        # Node struct definition, status/comparison macros, function prototypes
├── main.c       # CLI entry point, sign extraction, switch-case operation router
├── apc.c        # Doubly linked list primitives, validation, comparison, and cleanup
├── add.c        # Arbitrary-precision addition implementation
├── sub.c        # Magnitude-based subtraction with borrow handling
├── mul.c        # Positional shift and single-digit partial-product multiplication
├── div.c        # Repeated-subtraction integer and decimal division engine
├── Makefile     # Pattern-substituted build automation
└── README.md    # Project documentation
```

---

## Compile & Run Commands

### Build with Makefile (Recommended)
```bash
make
```

### Build Directly with GCC
```bash
gcc -Wall -Wextra *.c -o apc.out
```

### Clean Build Artifacts
```bash
make clean
```

### Execution Syntax
```bash
./apc.out <operand1> <operator> <operand2>
```
*(Note: Use `x` or `X` for multiplication in POSIX shells to prevent `*` wildcard expansion).*

---

## Sample Terminal Session

```text
$ make
gcc    -c -o add.o add.c
gcc    -c -o apc.o apc.c
gcc    -c -o div.o div.c
gcc    -c -o main.o main.c
gcc    -c -o mul.o mul.c
gcc    -c -o sub.o sub.c
gcc -o apc.out add.o apc.o div.o main.o mul.o sub.o

$ ./apc.out 762345678911232344455522 + 119835485936279949364
Operand 1: 762345678911232344455522
Operand 2: 119835485936279949364
Result: 762465514397168624404886

$ ./apc.out 762345678911232344455522 - 119835485936279949364
Operand 1: 762345678911232344455522
Operand 2: 119835485936279949364
Result: 762225843425296064506158

$ ./apc.out 762345678911232344455522 x 119835485936279949364
Operand 1: 762345678911232344455522
Operand 2: 119835485936279949364
Result: 91356064883750773594387361915825144310188008

$ ./apc.out 762345678911232344455522 / 119835485936279949364
Operand 1: 762345678911232344455522
Operand 2: 119835485936279949364
Result: 6361.60209936974722456957

$ ./apc.out -98765432109876543210 + 12345678901234567890
Operand 1: 98765432109876543210
Operand 2: 12345678901234567890
Result: -86419753208641975320

$ ./apc.out 123456789 / 0
Operand 1: 123456789
Operand 2: 0
Result: Error: Division by zero
```
