
#include "inverted.h"

void save_database(hash *HT)
{
    char backup_name[100];

    printf("\nEnter backup filename: ");
    scanf("%99s", backup_name);

    FILE *fptr = fopen(backup_name, "w");

    if (fptr == NULL)
    {
        printf("ERROR: Cannot create backup file\n");
        return;
    }

    int count = 0;

    for (int i = 0; i < 27; i++)
    {
        M_node *mtemp = HT[i].H_link;

        while (mtemp != NULL)
        {
            S_node *stemp = mtemp->sub_link;

            while (stemp != NULL)
            {
                fprintf(fptr, "%s %s %d\n",
                        mtemp->word,
                        stemp->filename,
                        stemp->word_count);

                count++;

                stemp = stemp->sub_link;
            }

            mtemp = mtemp->main_link;
        }
    }

    fclose(fptr);

    printf("\nDatabase saved successfully!\n");
    printf("Total records saved: %d\n", count);
}
