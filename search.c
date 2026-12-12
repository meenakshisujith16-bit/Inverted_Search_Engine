
#include "inverted.h"
#include <ctype.h>

void search_database(hash *HT)
{
    char word[25];
    char input[128];
    int key;
    int found = 0;
    int ch;

    printf("\nEnter the word to search: ");

    // Clear the newline left by scanf in main
    while ((ch = getchar()) != '\n' && ch != EOF);

    // Read search input
    if (fgets(input, sizeof(input), stdin) == NULL)
    {
        printf("Invalid input\n");
        return;
    }

    // Check for input longer than the buffer
    if (strchr(input, '\n') == NULL)
    {
        while ((ch = getchar()) != '\n' && ch != EOF);

        printf("Word is too long\n");
        return;
    }

    // Remove newline
    input[strcspn(input, "\n")] = '\0';

    // Check empty input
    if (input[0] == '\0')
    {
        printf("Search word cannot be empty\n");
        return;
    }

    // Check word length
    if (strlen(input) >= sizeof(word))
    {
        printf("Word is too long (maximum 24 characters)\n");
        return;
    }

    strcpy(word, input);

    // Convert word to lowercase
    for (int i = 0; word[i] != '\0'; i++)
    {
        word[i] = tolower((unsigned char)word[i]);
    }

    // Calculate hash index
    key = get_index(word);

    if (key < 0 || key >= 27)
    {
        printf("Invalid word\n");
        return;
    }

    // Search Main Node
    M_node *mtemp = HT[key].H_link;

    while (mtemp != NULL)
    {
        if (strcmp(mtemp->word, word) == 0)
        {
            found = 1;

            printf("\nWord found: %s\n", mtemp->word);
            printf("File count: %d\n", mtemp->file_count);

            // Traverse Sub Node
            S_node *stemp = mtemp->sub_link;

            while (stemp != NULL)
            {
                printf("\nFile name  : %s\n", stemp->filename);
                printf("Word count : %d\n", stemp->word_count);

                stemp = stemp->sub_link;
            }

            break;
        }

        mtemp = mtemp->main_link;
    }

    if (found == 0)
    {
        printf("\nWord '%s' not found in database\n", word);
    }
}
