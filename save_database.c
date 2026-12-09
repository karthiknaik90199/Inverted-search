#include "inverted_index.h"

int save_database(HashNode *hash_table[])
{
    char filename[50];

    printf("Enter backup fileName with (.txt extension): ");
    scanf("%49s", filename);

    // Step 1: Validate extension
    if (validate_extension(filename) != SUCCESS)
    {
        printf("Invalid file extension\n");
        return FAILURE;
    }

    // Step 2: Check whether database is empty
    int empty = 1;

    for (int i = 0; i < SIZE; i++)
    {
        if (hash_table[i] != NULL &&
            hash_table[i]->link != NULL)
        {
            empty = 0;
            break;
        }
    }

    if (empty)
    {
        printf("Database is empty. Cannot save.\n");
        return FAILURE;
    }

    // Step 3: Prevent overwriting an input file
    for (int i = 0; i < SIZE; i++)
    {
        if (hash_table[i] == NULL)
            continue;

        MainNode *temp = hash_table[i]->link;

        while (temp != NULL)
        {
            SubNode *sub = temp->sub_link;

            while (sub != NULL)
            {
                if (strcmp(sub->file_name, filename) == 0)
                {
                    printf("Error: Backup filename matches an input file.\n");
                    printf("Choose a different backup filename.\n");
                    return FAILURE;
                }

                sub = sub->link;
            }

            temp = temp->link;
        }
    }

    // Step 4: Open backup file
    FILE *fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Unable to create backup file\n");
        return FAILURE;
    }

    // Step 5: Save database
    for (int i = 0; i < SIZE; i++)
    {
        if (hash_table[i] == NULL)
            continue;

        MainNode *temp = hash_table[i]->link;

        while (temp != NULL)
        {
            fprintf(fp, "#%d;%s;%d;",
                    i, temp->word, temp->word_count);

            SubNode *sub = temp->sub_link;

            while (sub != NULL)
            {
                fprintf(fp, "%s;%d;",
                        sub->file_name, sub->file_count);

                sub = sub->link;
            }

            fprintf(fp, "\n");

            temp = temp->link;
        }
    }

    fclose(fp);

    printf("\n[SUCCESS] Database saved to %s successfully.\n",
           filename);

    return SUCCESS;
}
