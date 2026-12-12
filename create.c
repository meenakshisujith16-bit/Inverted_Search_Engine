
#include "inverted.h"
#include <ctype.h>

// Function to insert or update a word in the database

static int add_word_to_database(hash *HT, char *word, char *filename)
{
    int key = get_index(word);

    if (key < 0 || key >= 27)
    {
        return FAILURE;
    }

    M_node *m_link = HT[key].H_link;
    M_node *m_prev = NULL;

    // Case 1: Hash bucket is empty

    if (m_link == NULL)
    {
        M_node *m_new = malloc(sizeof(M_node));
        S_node *s_new = malloc(sizeof(S_node));

        if (m_new == NULL || s_new == NULL)
        {
            free(m_new);
            free(s_new);
            return FAILURE;
        }

        strcpy(m_new->word, word);
        m_new->file_count = 1;
        m_new->main_link = NULL;
        m_new->sub_link = s_new;

        strcpy(s_new->filename, filename);
        s_new->word_count = 1;
        s_new->sub_link = NULL;

        HT[key].H_link = m_new;

        return SUCCESS;
    }

    // Case 2: Hash bucket is not empty

    while (m_link != NULL)
    {
        // Check whether word already exists

        if (strcmp(m_link->word, word) == 0)
        {
            S_node *s_link = m_link->sub_link;
            S_node *s_prev = NULL;

            // Search for filename in Sub Node list

            while (s_link != NULL)
            {
                if (strcmp(s_link->filename, filename) == 0)
                {
                    // Same word and same file

                    s_link->word_count++;

                    return SUCCESS;
                }

                s_prev = s_link;
                s_link = s_link->sub_link;
            }

            // Word exists but filename is different

            S_node *s_new = malloc(sizeof(S_node));

            if (s_new == NULL)
            {
                return FAILURE;
            }

            strcpy(s_new->filename, filename);
            s_new->word_count = 1;
            s_new->sub_link = NULL;

            s_prev->sub_link = s_new;

            m_link->file_count++;

            return SUCCESS;
        }

        // Move to next Main Node

        m_prev = m_link;
        m_link = m_link->main_link;
    }

    // Case 3: Word does not exist

    M_node *m_new = malloc(sizeof(M_node));
    S_node *s_new = malloc(sizeof(S_node));

    if (m_new == NULL || s_new == NULL)
    {
        free(m_new);
        free(s_new);
        return FAILURE;
    }

    strcpy(m_new->word, word);
    m_new->file_count = 1;
    m_new->main_link = NULL;
    m_new->sub_link = s_new;

    strcpy(s_new->filename, filename);
    s_new->word_count = 1;
    s_new->sub_link = NULL;

    // Attach new Main Node at the end

    m_prev->main_link = m_new;

    return SUCCESS;
}

// Function to create database

void create_database(hash *HT, F_node *head)
{
    F_node *temp = head;
    char word[25];

    if (head == NULL)
    {
        printf("ERROR: No input files available\n");
        return;
    }

    // Traverse all input files

    while (temp != NULL)
    {
        FILE *fptr = fopen(temp->f_name, "r");

        if (fptr == NULL)
        {
            printf("ERROR: Cannot open %s\n", temp->f_name);

            temp = temp->link;
            continue;
        }

        printf("\nINFO: Processing file: %s\n", temp->f_name);

        // Read words one by one

        while (fscanf(fptr, "%24s", word) == 1)
        {
            int ch = fgetc(fptr);

            // Check whether the word exceeds 24 characters
            if (ch != EOF && !isspace((unsigned char)ch))
            {
                while (ch != EOF && !isspace((unsigned char)ch))
                {
                    ch = fgetc(fptr);
                }

                printf("WARNING: Word exceeds 24 characters. Skipping it.\n");
                continue;
            }

            for (int i = 0; word[i] != '\0'; i++)
            {
                word[i] = tolower((unsigned char)word[i]);
            }

            if (add_word_to_database(HT, word, temp->f_name) == FAILURE)
            {
                printf("ERROR: Database insertion failed\n");
                fclose(fptr);
                return;
            }
        }

        fclose(fptr);

        printf("SUCCESS: Database created for %s\n",
               temp->f_name);

        temp = temp->link;
    }

    printf("\nDatabase creation completed successfully!\n");
}
