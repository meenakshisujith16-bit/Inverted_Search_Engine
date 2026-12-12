
#include "inverted.h"

void display_database(hash *HT)
{
    int i;
    int empty = 1;

    printf("\n========== DATABASE ==========\n");

    for (i = 0; i < 27; i++)
    {
        M_node *mtemp = HT[i].H_link;

        if (mtemp == NULL)
        {
            continue;
        }

        printf("\nIndex : %d\n", HT[i].index);

        while (mtemp != NULL)
        {
            empty = 0;

            printf("\nWord       : %s\n", mtemp->word);
            printf("File count : %d\n", mtemp->file_count);

            S_node *stemp = mtemp->sub_link;

            while (stemp != NULL)
            {
                printf("File name  : %s\n", stemp->filename);
                printf("Word count : %d\n", stemp->word_count);

                stemp = stemp->sub_link;
            }

            mtemp = mtemp->main_link;
        }
    }

    if (empty)
    {
        printf("Database is empty!\n");
    }

    printf("\n==============================\n");
}
