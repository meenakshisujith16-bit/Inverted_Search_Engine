# Inverted Search Engine

A command-line **Inverted Search Engine developed using C programming** that indexes words from multiple text files and allows users to search for specific words across the indexed files.

This project uses Hash Tables and Linked Lists to efficiently organize and retrieve word information, demonstrating the practical application of Data Structures and Algorithms, file handling, and dynamic memory allocation in C.

## Features

- **File Validation:** Validates input text files and checks for duplicate filenames before database creation.
- **Database Creation:** Reads multiple text files, extracts words, and builds an inverted index.
- **Word Indexing:** Stores each unique word along with the files in which it appears.
- **Frequency Tracking:** Maintains the occurrence count of each word in individual files.
- **Display Database:** Displays the indexed words, associated filenames, and their occurrence counts.
- **Search Database:** Searches for a given word and displays the files containing that word along with its frequency.
- **Save Database:** Saves the generated inverted index into a backup file.
- **Update Database:** Reconstructs the database using previously saved backup information.
- **Hash Table Implementation:** Uses a hash table to organize words into indexed locations for efficient searching.
- **Linked List Management:** Uses linked lists to maintain word and file-related information.

## Technologies Used

- C Programming
- GCC Compiler
- Visual Studio Code
- Data Structures and Algorithms
- Hash Tables
- Singly Linked Lists
- Dynamic Memory Allocation
- File Handling

## Project Structure

```text
Inverted-Search-Engine/
│
├── main.c
├── inverted_search.h
├── inverted.c
├── create_database.c
├── display_database.c
├── search_database.c
├── save_database.c
├── update_database.c
├── README.md
└── sample_files/
    ├── file1.txt
    ├── file2.txt
    └── file3.txt
```

*Note: The source filenames and folder organization above are illustrative. Update them to match your actual project files.*

## Getting Started

### Prerequisites

- GCC compiler
- Visual Studio Code or any C development environment
- Basic understanding of C programming and Data Structures

### Clone the Repository

```bash
git clone https://github.com/meenakshisujith16-bit/Inverted_Search_Engine.git
```

Navigate to the project directory:

```bash
cd Inverted_Search_Engine
```

### Compile the Project

```bash
gcc *.c -o inverted_search
```

*If the project contains additional testing files with separate `main()` functions, compile only the required project source files.*

### Run the Application

```bash
./inverted_search file1.txt file2.txt file3.txt
```

*Note: The command-line arguments should match the filename validation and input format implemented in your project.*

## Screenshots

Screenshots demonstrating database creation, database display, word searching, saving, and updating operations will be added here.

## Concepts Demonstrated

- Hash Tables
- Singly Linked Lists
- Structures and pointers
- Dynamic memory allocation
- Modular programming
- File handling using `fopen()`, `fscanf()`, `fgets()`, `fprintf()`, and `fclose()`
- String manipulation
- Hashing techniques
- Searching and indexing
- Database creation and backup management

## Learning Outcomes

Working on this project helped me strengthen my understanding of Data Structures and Algorithms, particularly Hash Tables and Linked Lists.

It also provided practical experience in processing multiple text files, building an inverted index, tracking word frequencies, and implementing database operations using dynamic data structures in C.

## Future Enhancements

- Improve search performance for large collections of files.
- Support more advanced text-processing techniques.
- Add case-insensitive searching.
- Improve file validation and error handling.
- Extend support for additional search operations.

## Author

**Meenakshi Sujith**

- GitHub: [meenakshisujith16-bit](https://github.com/meenakshisujith16-bit)

---

⭐ If you find this project interesting, feel free to explore the repository!
