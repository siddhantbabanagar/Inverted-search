# Inverted Search using Data Structures in C

## Overview

The Inverted Search project is a command-line based application developed in the C programming language that creates an inverted index from multiple text files.  
It helps users quickly search for a word and identify in which files the word exists along with the number of occurrences.

This project demonstrates the practical implementation of:
- Hash Tables
- Linked Lists
- File Handling
- Dynamic Memory Allocation
- String Processing
- Data Structures Concepts

The project is completely menu-driven and works on multiple `.txt` files passed through command-line arguments.

---

# What is Inverted Search?

An Inverted Search or Inverted Index is a data structure used to map words to the documents containing them.

Instead of searching every file line-by-line each time, the program stores:
- the word
- the file names containing the word
- the count of occurrences

This makes searching very fast and efficient.

---

# Real World Applications

Inverted indexing is widely used in:
- Search Engines (Google, Bing)
- Document Search Systems
- Library Databases
- Text Analytics
- Search Suggestions
- File Searching Utilities
- Information Retrieval Systems

---

# Problem Statement

Searching for a word manually in multiple files is time-consuming and inefficient.

This project solves that problem by:
1. Reading multiple text files
2. Creating a searchable database
3. Storing word-to-file mapping
4. Allowing quick search operations

---

# Features

- Create inverted index database
- Search any word instantly
- Display complete database
- Update database with new files
- Save database into external file
- Handles duplicate files
- Validates empty files
- Handles special characters
- Case-insensitive searching
- Dynamic memory management

---

# Technologies Used

- C Programming
- Data Structures
- Hashing
- Linked Lists
- File Handling
- GCC Compiler
- Linux Command Line

---

# Tools and Utilities

- GCC Compiler
- Makefile Automation
- Linux Terminal
- Standard C Libraries

# Data Structures Used

## 1. Hash Table
Used to store words efficiently.

- Total buckets: 27
- `a-z` → 26 buckets
- Special characters/numbers → 1 bucket

This improves searching speed.

---

## 2. Linked List

### Main Node
Stores:
- Word
- File count
- Link to subnode

### Sub Node
Stores:
- Filename
- Word occurrence count

---

# Project Structure

```bash
.
├── main.c
├── create.c
├── display.c
├── search.c
├── update.c
├── save.c
├── inverted.h
├── Makefile
├── file1.txt
├── file2.txt
└── README.md
```

---

# How the Project Works

## Step 1: File Validation

The program first validates:
- File existence
- Empty files
- Duplicate files
- File extension

Only valid `.txt` files are processed.

---

## Step 2: Database Creation

The program reads files word by word.

For every word:
1. Word is normalized
2. Hash index is calculated
3. Word is inserted into database
4. File details are updated

---

## Step 3: Searching

When the user searches:
1. Word is normalized
2. Bucket index is calculated
3. Word node is searched
4. File details are displayed

Search operation becomes very fast because of hashing.

---

# Hashing Logic

```c
Index = first_character - 'a'
```

Example:
- apple → bucket 0
- ball → bucket 1
- cat → bucket 2

Special characters and numbers go to bucket 26.

---

# Functionalities

## 1. Create Database

Creates inverted index from input files.

Example:
```bash
./a.out file1.txt file2.txt
```

---

## 2. Display Database

Displays:
- Word
- File names
- Occurrence count

Example Output:
```bash
Word : data
File : file1.txt   Count : 3
File : file2.txt   Count : 2
```

---

## 3. Search Database

Search any word.

Example:
```bash
Enter word : structures
```

Output:
```bash
Word found

File : file1.txt   Count : 4
File : file2.txt   Count : 1
```

---

## 4. Update Database

Add new files dynamically without recreating database.

---

## 5. Save Database

Stores database into:
```bash
database.txt
```

---

# Compilation and Execution

## Using Makefile

### Compile the Project

```bash
make
```

This generates the executable file:

```bash
a.out
```

---

### Run the Project

```bash
./a.out file1.txt file2.txt
```

---

### Clean Object and Executable Files

```bash
make clean
```

This removes:
- object files (`*.o`)
- executable file (`a.out`)

---

# Why Makefile is Used?

The Makefile simplifies the compilation process for multi-file C projects.

Instead of compiling each file manually:

```bash
gcc main.c create.c display.c search.c update.c save.c
```

we can simply use:

```bash
make
```

Benefits:
- Faster compilation
- Easy project management
- Cleaner workflow
- Automatically recompiles modified files only
- Commonly used in real software projects

# Sample Menu

```bash
------ INVERTED SEARCH MENU ------

1. Create Database
2. Display Database
3. Search Database
4. Update Database
5. Save Database
6. Exit
```

---

# Sample Input Files

## file1.txt

```txt
Data structures are important
Data structures improve searching
```

## file2.txt

```txt
Searching becomes faster using hashing
```

---

# Sample Output

```bash
Word : data
File : file1.txt   Count : 2

Word : searching
File : file1.txt   Count : 1
File : file2.txt   Count : 1
```

---

# Special Features Implemented

- Case-insensitive search
- Removal of special characters
- Duplicate file checking
- Dynamic database update
- Proper memory cleanup
- Menu-driven interface
- Hash-based searching

---

# Challenges Faced

- Handling duplicate words
- Managing linked lists
- Hash collision handling
- File parsing
- Special character filtering
- Dynamic memory allocation

---

# Learning Outcomes

Through this project, I learned:
- Real implementation of hashing
- Linked list manipulation
- File handling in C
- Dynamic memory allocation
- Modular programming
- Searching optimization techniques

---

# Future Enhancements

Possible future improvements:
- GUI version
- Phrase searching
- Wildcard searching
- File deletion support
- Database loading from file
- Ranking search results
- Support for PDFs and documents

---

#Results
<img width="978" height="243" alt="Screenshot 2026-05-26 141748" src="https://github.com/user-attachments/assets/a61c6c97-8409-4923-8213-d800326ee0b6" />
<img width="1075" height="277" alt="Screenshot 2026-05-26 144305" src="https://github.com/user-attachments/assets/126a3ea8-d2f5-4e14-acae-d9ec931930dc" />
<img width="812" height="573" alt="Screenshot 2026-05-26 144335" src="https://github.com/user-attachments/assets/21f367d5-5ac0-4194-88b8-d247db3b8d1d" />
<img width="675" height="533" alt="Screenshot 2026-05-26 144418" src="https://github.com/user-attachments/assets/b4c1b6e6-0326-432e-b268-5c3d664dba29" />
<img width="647" height="436" alt="Screenshot 2026-05-26 144441" src="https://github.com/user-attachments/assets/5bcb6974-6f14-4dd0-9cdb-4d3b91e32b7c" />




# Author

Siddhant Babanagar

Embedded Systems & C Programming Enthusiast

---

# Conclusion

This project demonstrates how inverted indexing works internally in search systems.  


It provides hands-on understanding of hashing, linked lists, and efficient searching techniques using the C programming language.

The project is simple, efficient, and useful for understanding real-world searching mechanisms used in modern software systems.
