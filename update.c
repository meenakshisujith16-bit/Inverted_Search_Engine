
#include "inverted.h"
#include <ctype.h>

//Free existing database 

static void free_database(hash *HT)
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

//Free existing file list 

static void free_file_list(F_node **head)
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

// Restore one word-file record 

static int restore_record(hash *HT, char *word,
                          char *filename, int count)
{
    int key = get_index(word);

    if (key < 0 || key >= 27 || count <= 0)
    {
        return FAILURE;
    }

    M_node *mtemp = HT[key].H_link;
    M_node *mprev = NULL;

    //Search Main Node 

    while (mtemp != NULL)
    {
        if (strcmp(mtemp->word, word) == 0)
        {
            break;
        }

        mprev = mtemp;
        mtemp = mtemp->main_link;
    }

    //Create Main Node if word is new 

    if (mtemp == NULL)
    {
        M_node *mnew = malloc(sizeof(M_node));

        if (mnew == NULL)
        {
            return FAILURE;
        }

        strcpy(mnew->word, word);
        mnew->file_count = 0;
        mnew->sub_link = NULL;
        mnew->main_link = NULL;

        if (mprev == NULL)
        {
            HT[key].H_link = mnew;
        }
        else
        {
            mprev->main_link = mnew;
        }

        mtemp = mnew;
    }

    // Search Sub Node 

    S_node *stemp = mtemp->sub_link;
    S_node *sprev = NULL;

    while (stemp != NULL)
    {
        if (strcmp(stemp->filename, filename) == 0)
        {
            // Record already exists 

            stemp->word_count = count;
            return SUCCESS;
        }

        sprev = stemp;
        stemp = stemp->sub_link;
    }

    // Create new Sub Node 

    S_node *snew = malloc(sizeof(S_node));

    if (snew == NULL)
    {
        return FAILURE;
    }

    strcpy(snew->filename, filename);
    snew->word_count = count;
    snew->sub_link = NULL;

    if (sprev == NULL)
    {
        mtemp->sub_link = snew;
    }
    else
    {
        sprev->sub_link = snew;
    }

    mtemp->file_count++;

    return SUCCESS;
}


// Update database from backup file 


int update_database(hash *HT, F_node **head)
{
    char backup_name[100];
    char line[128];
    char word[25];
    char filename[20];
    int count;
    int valid_records = 0;

    printf("\nEnter backup filename: ");

    if (scanf("%99s", backup_name) != 1)
    {
        printf("ERROR: Invalid backup filename\n");
        return FAILURE;
    }

    FILE *fptr = fopen(backup_name, "r");

    if (fptr == NULL)
    {
        printf("ERROR: Cannot open backup file\n");
        return FAILURE;
    }

    // First pass: Validate backup records

    while (fgets(line, sizeof(line), fptr) != NULL)
    {
        char extra;

        if (sscanf(line, "%24s %19s %d %c",
                   word, filename, &count, &extra) != 3 || count <= 0)
        {
            printf("ERROR: Invalid backup record\n");
            fclose(fptr);
            return FAILURE;
        }

        valid_records++;
    }

    if (ferror(fptr))
    {
        printf("ERROR: Error reading backup file\n");
        fclose(fptr);
        return FAILURE;
    }

    if (valid_records == 0)
    {
        printf("ERROR: Backup file is empty\n");
        fclose(fptr);
        return FAILURE;
    }

    // Create temporary database

    hash temp_HT[27];
    F_node *temp_head = NULL;

    hash_update(temp_HT);

    // Move file pointer to beginning

    rewind(fptr);

    // Second pass: Restore into temporary database

    while (fgets(line, sizeof(line), fptr) != NULL)
    {
        if (sscanf(line, "%24s %19s %d",
                   word, filename, &count) != 3)
        {
            printf("ERROR: Invalid backup record\n");

            free_database(temp_HT);
            free_file_list(&temp_head);

            fclose(fptr);
            return FAILURE;
        }

        // Convert word to lowercase

        for (int i = 0; word[i] != '\0'; i++)
        {
            word[i] = tolower((unsigned char)word[i]);
        }

        // Restore into temporary database

        if (restore_record(temp_HT, word, filename, count) == FAILURE)
        {
            printf("ERROR: Database restoration failed\n");

            free_database(temp_HT);
            free_file_list(&temp_head);

            fclose(fptr);
            return FAILURE;
        }

        // Reconstruct temporary file list

        if (check_duplicates(temp_head, filename) == FAILURE)
        {
            if (insert_last(&temp_head, filename) == FAILURE)
            {
                printf("ERROR: File list allocation failed\n");

                free_database(temp_HT);
                free_file_list(&temp_head);

                fclose(fptr);
                return FAILURE;
            }
        }
    }

    if (ferror(fptr))
    {
        printf("ERROR: Error reading backup file\n");

        free_database(temp_HT);
        free_file_list(&temp_head);

        fclose(fptr);
        return FAILURE;
    }

    fclose(fptr);

    // Restoration successful: Replace existing database

    free_database(HT);
    free_file_list(head);

    for (int i = 0; i < 27; i++)
    {
        HT[i].H_link = temp_HT[i].H_link;
        temp_HT[i].H_link = NULL;
    }

    *head = temp_head;
    temp_head = NULL;

    printf("\nDatabase updated successfully!\n");

    printf("\nRestored filenames:\n");
    print_filenames(*head);

    return SUCCESS;
}
