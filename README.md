# 🧮 APC – Arbitrary Precision Calculator (C Project)

## 📘 Overview
The **APC (Arbitrary Precision Calculator)** is a C-based project that performs arithmetic operations — **Addition, Subtraction, Multiplication, and Division** — on large integers that exceed the limits of standard data types (`int`, `long long`, etc.).

It uses **doubly linked lists** to store and process each digit, enabling precise mathematical operations on numbers of any size.

---

## 🚀 Features
- Supports **Addition (+)**, **Subtraction (-)**, **Multiplication (x)**, and **Division (/)**.
- Handles **very large integers** beyond native data type limits.
- Handles **positive and negative numbers** correctly.
- Prevents division by zero.
- Implements **manual arithmetic logic** (no built-in operators used for large calculations).
- Fully modular design with separate files for each operation.

---

## 🧩 Project Structure
```
APC/
│
├── addition.c          # Logic for large number addition
├── subtraction.c       # Logic for large number subtraction
├── multiplication.c    # Logic for large number multiplication
├── division.c          # Logic for large number division
├── validate.c          # Input validation and linked list creation
├── main.c              # Driver function
├── apc.h               # Header file with prototypes and macros
└── README.md           # Project documentation (this file)
```

---

## ⚙️ Compilation & Execution

### Compile:
```bash
gcc main.c addition.c subtraction.c multiplication.c division.c validate.c -o a.out
```

### Run:
```bash
./a.out <num1> <operator> <num2>
```

### Example Runs:
```bash
./a.out 123456789123456789 + 987654321987654321
./a.out -123456789 * 789
./a.out 999999999999999999 / 9
./a.out 1000 - 1000
```

---

## 🧠 Core Logic

### Data Structure
Each digit of a number is stored as a node in a **doubly linked list**:
```c
typedef struct node {
    struct node *prev;
    int data;
    struct node *next;
} Dlist;
```
This allows traversal in both directions (for operations like addition/subtraction from the end).

---

## 🔧 Functions Overview

### 1️⃣ Validation
- `int validate(char **argv)` – Ensures operator is valid and operands are numeric.
- `int create_list(Dlist **head, Dlist **tail, char *str)` – Converts string to linked list.

### 2️⃣ Arithmetic Operations
- `addition()` – Performs large number addition.
- `subtraction()` – Performs subtraction with borrow logic.
- `multiplication()` – Implements long multiplication using addition helper.
- `division()` – Performs long division and returns quotient.

### 3️⃣ Utility Functions
- `insert_at_last()` – Appends new nodes.
- `delete_list()` – Frees list memory.
- `print_list()` – Prints numbers.
- `check_operands()` – Compares operand size/value.
- `check_signness()` – Handles sign logic.
- `is_zero()` – Checks for zero operand.

---

## 🧾 Example Output
```bash
$ ./a.out 999999999999999999 + 1
1000000000000000000

$ ./a.out -12345 * 123
-1518435

$ ./a.out 5 / 9
0

$ ./a.out 123 / 12
10

$ ./a.out 0 / 9
0
```

---

## 🧱 Error Handling

| Condition | Output / Behavior |
|------------|-------------------|
| Division by zero | “Division operation failed” |
| Invalid operator | “Invalid operator!” |
| Invalid operands | “Operand must contain integers from 0 to 9” |
| Memory allocation failure | Graceful exit with error message |

---

## 🧩 Key Strengths
- Modular and maintainable design.
- No global variables — all data passed through parameters.
- Proper memory management (no leaks).
- Efficient linked list arithmetic algorithms.

---

## 🏁 Conclusion
The **APC Project** demonstrates how large integer arithmetic can be implemented manually using fundamental data structures and logic.  
It provides a deep understanding of:
- Linked list manipulation  
- Carry/borrow arithmetic  
- Memory and sign handling  
- Algorithmic design of core math operations  

This project is an excellent example of **data structure-based numerical computing in C**.
