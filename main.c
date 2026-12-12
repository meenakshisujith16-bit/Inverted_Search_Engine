/*

DOCUMENTATION:

Name        : Meenakshi Sujith
Student ID  : 26018_105
Batch ID    : 26018D
Start Date  : 30-11-2026
End Date    : 10-12-2026
Description : Inverted Search Engine


PROJECT DESCRIPTION:

* The Inverted Search Engine is a command-line application developed using C programming.
* It creates an inverted index that maps each unique word to the files in which it appears.
* The project uses a Hash Table with 27 buckets to organize words based on their first character.
* Each bucket contains a linked list of main nodes to handle hash collisions.
* Each main node stores a unique word, the number of files containing that word and a pointer to its sub-node list.
* The sub-node linked list stores the filenames and the frequency of each word in those files.
* The application supports creating, displaying, searching, saving and updating the database.
* The project demonstrates file handling, structures, pointers, dynamic memory allocation, hashing and linked list operations.
* It also handles duplicate filenames, empty files, invalid inputs, long words and backup file validation.


DATA STRUCTURES USED:

Hash Table:
→ Uses 27 buckets to store words based on their first character.
→ Alphabetical characters are mapped to indices 0–25.
→ Words beginning with non-alphabetical characters are stored at index 26.

Main Node:
→ Stores a unique word, file count and pointers to the sub-node and next main node.
→ Handles words belonging to the same hash index.

Sub Node:
→ Stores the filename, word frequency and pointer to the next sub-node.
→ Maintains the occurrence count of a word in each file.

File Linked List:
→ Maintains the list of validated input filenames.


FUNCTIONS USED:

validate_files():
→ Validates the input files provided through command-line arguments.
→ Checks file availability, empty files, duplicate filenames and filename length.

insert_last():
→ Creates and inserts a new filename node at the end of the file linked list.

check_duplicates():
→ Checks whether a filename already exists in the file linked list.

print_filenames():
→ Displays the list of validated input filenames.

get_index():
→ Calculates the hash index based on the first character of a word.
→ Maps alphabetical characters to indices 0–25 and non-alphabetical characters to index 26.

hash_update():
→ Initializes all 27 hash table buckets and sets their main-node pointers to NULL.

create_database():
→ Reads the validated input files, extracts words, converts them to lowercase and inserts them into the hash table.
→ Maintains the frequency of each word in the respective files.

add_word_to_database():
→ Searches for an existing word in the hash table.
→ Creates main and sub nodes when required and updates word frequency for repeated occurrences.

display_database():
→ Displays the complete inverted index, including hash index, word, file count, filenames and word frequencies.

search_database():
→ Searches for a given word in the hash table and displays the files containing that word along with its occurrence count.
→ Supports case-insensitive searching.

save_database():
→ Saves the inverted index into a backup file in the format:
  word filename word_count

update_database():
→ Reads the backup file, validates its records and reconstructs the database.
→ Uses a temporary hash table to preserve the existing database if restoration fails.

restore_record():
→ Restores an individual word-file record into the hash table.
→ Creates main and sub nodes or updates the existing word frequency.


FILES USED:

main.c:
→ Handles command-line arguments, initializes the hash table and displays the menu.
→ Calls the functions for database creation, display, saving, searching and updating.
→ Frees dynamically allocated memory before program termination.

inverted.c:
→ Contains file validation, filename linked list operations, duplicate checking, hash index calculation and hash table initialization.

create.c:
→ Contains the implementation of database creation and insertion of words into the hash table.

display.c:
→ Contains the implementation for displaying the inverted index.

search.c:
→ Contains the implementation for searching words in the database.

save.c:
→ Contains the implementation for saving the database into a backup file.

update.c:
→ Contains the implementation for validating backup records and restoring the database.

inverted.h:
→ Defines the structures, macros, constants and function declarations shared by the project.


SUPPORTED OPERATIONS:

1. Create Database:
→ Reads the input files and constructs the inverted index.

2. Display Database:
→ Displays all words stored in the hash table along with their filenames and word frequencies.

3. Save Database:
→ Saves the current database into a backup file.

4. Search:
→ Searches for a particular word and displays the files in which it occurs.

5. Update Database:
→ Restores the database from a previously saved backup file.

6. Exit:
→ Frees allocated memory and terminates the application.


SAMPLE OUTPUT:

Command:
./a.out file1.txt file2.txt file3.txt

Menu:
1. Create Database
2. Display Database
3. Save Database
4. Search
5. Update Database
6. Exit


Sample Database:

Index : 7

Word       : hello
File count : 2

File name  : file1.txt
Word count : 2

File name  : file2.txt
Word count : 1


Sample Search:

Enter the word to search: hello

Word found: hello
File count: 2

File name  : file1.txt
Word count : 2

File name  : file2.txt
Word count : 1


Sample Update:

Enter backup filename: backup.txt

Database updated successfully!

*/

#include "inverted.h"

static void free_main_database(hash *HT)
{
    for (int i = 0; i < 27; i++)
    {
        M_node *mtemp = HT[i].H_link;

        while (mtemp != NULL)
        {
            M_node *mnext = mtemp->main_link;

            S_node *stemp = mtemp->sub_link;

            while (stemp != NULL)
            {
                S_node *snext = stemp->sub_link;
                free(stemp);
                stemp = snext;
            }

            free(mtemp);
            mtemp = mnext;
        }

        HT[i].H_link = NULL;
    }
}

static void free_input_files(F_node **head)
{
    F_node *temp = *head;

    while (temp != NULL)
    {
        F_node *next = temp->link;
        free(temp);
        temp = next;
    }

    *head = NULL;
}

int main(int argc, char *argv[])
{
    F_node *head = NULL;
    hash HT[27];

    // Initialize hash table
    hash_update(HT);

    // Check command-line arguments
    if (argc < 2)
    {
        printf("INFO : Please provide input files\n");
        return FAILURE;
    }

    // Validate input files
    validate_files(argv, &head);

    // Print validated filenames
    print_filenames(head);

    // Check whether any valid files are available
    if (head == NULL)
    {
        printf("INFO : No valid input files available\n");
        return FAILURE;
    }

    int option;
    int db_created = 0;

    do
    {
        printf("Select your choice among following operations:\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Save Database\n");
        printf("4. Search\n");
        printf("5. Update Database\n");
        printf("6. Exit\n\n");
        printf("Enter your choice : ");

        if (scanf("%d", &option) != 1)
        {
            printf("INFO : Please enter a valid option\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;

            option = 0;
            continue;
        }

        switch (option)
        {
        case 1:
            if (db_created == 1)
            {
                printf("Database already created\n");
                break;
            }

            create_database(HT, head);
            db_created = 1;
            break;

        case 2:
            display_database(HT);
            break;

        case 3:
            save_database(HT);
            break;

        case 4:
            search_database(HT);
            break;

        case 5:
            update_database(HT, &head);
            break;

        case 6:
            printf("Exiting...\n");
            break;

        default:
            printf("INFO : Please enter the valid option\n");
        }

    } while (option != 6);
    // Free allocated memory before exiting
    free_main_database(HT);
    free_input_files(&head);

    return SUCCESS;
}
