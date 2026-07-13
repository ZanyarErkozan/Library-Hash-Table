# Library System – Hash Table Implementation

**Author:** Zanyar Erkozan

---

## 📋 Overview

A C-based **Library Management System** utilizing an advanced **Hash Table** data structure to manage student book borrowings. The system parses borrow records from a text file and dynamically hashes student profiles into the table. It handles collisions using user-selectable resolution techniques and supports dynamic rehashing when the load factor exceeds 0.5.

---

## ⚙️ Features

- **Custom Hash Function:** Calculates keys by multiplying the digits of a given Student ID.
- **Dynamic Hash Table Resizing (Rehashing):** Automatically doubles the table size to the next prime number when the load factor (`> 0.5`) is exceeded.
- **Collision Resolution Techniques:**
  1. **Linear Probing:** `f(i) = i`
  2. **Quadratic Probing:** `f(i) = i^2`
  3. **Double Hashing:** `f(i) = i * hash2(x)` where `hash2(x) = 7 - (key % 7)`
- **Linked-List Integration:** Each hash table entry (Student) manages a LIFO linked-list of their borrowed books (`BorrowRecord`).
- **Interactive Console Menu:** Search for students, print table structure, and return books dynamically.

---

## 🛠️ Data Structures

### `Student` & `HashEntry`
Each slot in the hash table contains a `HashEntry` struct, tracking whether it is occupied and storing a `Student` object.

### `BorrowRecord` (Linked List)
Each student maintains a linked-list of borrowed books:
- `borrowID`
- `bookTitle`
- `author`
- `borrowDate`
- `next` (pointer to next record)

---

## 🚀 How to Run

1. **Prerequisites:** Ensure you have a C compiler (like GCC) installed.
2. **Input File:** Create a `borrowed_books.txt` file in the same directory using the format:
   `StudentID;StudentName;BorrowID;BookTitle;Author;Date`
3. **Compile:**
   ```bash
   gcc library_hash_table.c -o library_hash_table
   ```
4. **Execute:**
   ```bash
   ./library_hash_table
   ```

Upon running, the program will ask you to select a collision resolution technique. After reading the initial text file, you can interact with the system via the command-line menu.

---

## 📁 Files

| File | Description |
|---|---|
| `library_hash_table.c` | Main C program containing hash table logic, rehashing, and linked-list operations |
