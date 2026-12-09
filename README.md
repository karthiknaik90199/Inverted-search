# Inverted Search Engine in C

## 📌 Project Overview

The Inverted Search Engine is a C programming project that indexes words from multiple text files and allows users to search for words efficiently.

It uses a **Hash Table and Linked Lists** to store words, file information, and word frequencies. The database can also be saved into a backup file and loaded again when the program restarts.

## 🚀 Features

- Create an inverted index from multiple text files.
- Store words using a hash table.
- Maintain word frequencies for individual files.
- Search for words without case sensitivity.
- Display the complete database in tabular format.
- Update the existing database with new files.
- Detect duplicate input files.
- Validate file extensions and file accessibility.
- Detect empty files.
- Save database records into a backup file.
- Load previously saved database records.

## 🛠️ Technologies Used

- Programming Language: C
- Data Structures: Hash Table, Singly Linked Lists
- Concepts: File Handling, Dynamic Memory Allocation, String Handling
- Compiler: GCC
- Build Tool: Makefile
- Platform: Linux / WSL

## 📂 Project Structure

```text
Inverted-Search/
│
├── main.c
├── inverted_index.h
├── create_database.c
├── display_database.c
├── search_database.c
├── update_database.c
├── save_database.c
├── load_database.c
├── validation.c
├── Makefile
├── file1.txt
└── file2.txt
```

## ⚙️ Compilation

Compile the project using the Makefile:

```bash
make
```

To remove object files and the executable:

```bash
make clean
```

Alternatively, compile manually:

```bash
gcc -Wall -Wextra *.c -o inverted_search
```

## ▶️ Execution

Run the program with input text files:

```bash
./inverted_search file1.txt file2.txt
```

At startup, enter the backup filename when prompted.

## 📋 Menu Options

```text
1. Create Database
2. Display Database
3. Search Database
4. Update Database
5. Save Database
6. Exit
```

### 1. Create Database
Reads words from the input files and creates the inverted index.

### 2. Display Database
Displays the indexed words, hash index, file count, filenames, and word frequencies.

### 3. Search Database
Searches for a word and displays the files in which it occurs.

### 4. Update Database
Adds a new input file to the existing database while checking for duplicate filenames.

### 5. Save Database
Saves the indexed database into a backup text file.

### 6. Exit
Terminates the application.

## 📊 Sample Database Output

| Index | Word | File Count | File Name | Word Count |
|---|---|---:|---|---:|
| 0 | apple | 2 | file1.txt | 2 |
| 0 | apple | 2 | file2.txt | 1 |
| 1 | banana | 1 | file1.txt | 1 |
| 12 | mango | 2 | file1.txt | 1 |
| 12 | mango | 2 | file2.txt | 1 |

## 🧠 Concepts Learned

- Hash table implementation
- Singly linked list operations
- Dynamic memory allocation
- File handling in C
- String manipulation
- Searching and indexing
- Modular programming
- Makefile and GCC compilation
- Database backup and restoration

## 👨‍💻 Author

Karthik

## 📜 License

This project is intended for educational and learning purposes.
