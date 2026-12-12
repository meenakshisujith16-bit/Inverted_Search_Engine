#include "inverted.h"

/* Function definitions */

// Calculate Hash Index

int get_index(char *word)
{
    char ch;

    if (word == NULL || word[0] == '\0')
    {
        return -1;
    }

    ch = word[0];

    if (ch >= 'A' && ch <= 'Z')
    {
        ch = ch + 32;
    }

    if (ch >= 'a' && ch <= 'z')
    {
        return (ch % 97);
    }

    return 26;
}

// Initialize Hash Table

void hash_update(hash HT[])
{
    int i;

    for (i = 0; i < 27; i++)
    {
        HT[i].index = i;
        HT[i].H_link = NULL;
    }
}

void validate_files(char *argv[], F_node **head)
{
    int i = 1;

    while (argv[i] != NULL)
    {
        FILE *fptr;
        F_node *new_node;

        // Check filename length
        if (strlen(argv[i]) >= sizeof(((F_node *)0)->f_name))
        {
            printf("Filename too long: %s\n", argv[i]);
            i++;
            continue;
        }

        // Check .txt extension
        char *ext = strrchr(argv[i], '.');

        if (ext == NULL || strcmp(ext, ".txt") != 0)
        {
            printf("Invalid file extension: %s\n", argv[i]);
            i++;
            continue;
        }

        // Check file availability
        fptr = fopen(argv[i], "r");

        if (fptr == NULL)
        {
            printf("File not available: %s\n", argv[i]);
            i++;
            continue;
        }

        // Check empty file
        fseek(fptr, 0, SEEK_END);

        if (ftell(fptr) == 0)
        {
            printf("File is empty: %s\n", argv[i]);
            fclose(fptr);
            i++;
            continue;
        }

        fclose(fptr);

        // Check duplicate filename
        if (check_duplicates(*head, argv[i]) == SUCCESS)
        {
            printf("Duplicate file: %s\n", argv[i]);
            i++;
            continue;
        }

        // Insert filename
        new_node = malloc(sizeof(F_node));

        if (new_node == NULL)
        {
            printf("Memory allocation failed\n");
            return;
        }

        strcpy(new_node->f_name, argv[i]);
        new_node->link = NULL;

        if (*head == NULL)
        {
            *head = new_node;
        }
        else
        {
            F_node *temp = *head;

            while (temp->link != NULL)
            {
                temp = temp->link;
            }

            temp->link = new_node;
        }

        printf("File added: %s\n", argv[i]);

        i++;
    }
}

// Insert Filename at Last

int insert_last(F_node **head, char *f_name)
{
    F_node *new_node;
    F_node *temp;

    if (head == NULL || f_name == NULL)
        return FAILURE;

    if (strlen(f_name) >= sizeof(((F_node *)0)->f_name))
        return FAILURE;

    if (check_duplicates(*head, f_name) == SUCCESS)
        return FAILURE;

    new_node = malloc(sizeof(F_node));

    if (new_node == NULL)
        return FAILURE;

    strcpy(new_node->f_name, f_name);
    new_node->link = NULL;

    if (*head == NULL)
    {
        *head = new_node;
        return SUCCESS;
    }

    temp = *head;

    while (temp->link != NULL)
    {
        temp = temp->link;
    }

    temp->link = new_node;

    return SUCCESS;
}

int check_duplicates(F_node *head, char *f_name)
{
    F_node *temp = head;

    while (temp != NULL)
    {
        if (strcmp(temp->f_name, f_name) == 0)
            return SUCCESS;

        temp = temp->link;
    }

    return FAILURE;
}

int print_filenames(F_node *head)
{
    F_node *temp = head;

    if (temp == NULL)
    {
        printf("No valid files available\n");
        return FAILURE;
    }

    printf("\nList of input files:\n");

    while (temp != NULL)
    {
        printf("%s\n", temp->f_name);
        temp = temp->link;
    }

    return SUCCESS;
}
