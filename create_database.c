#include "inverted_index.h"

// Calculate hash index
int hash_function(char *word)
{
    if (isalpha((unsigned char)word[0]))
        return tolower((unsigned char)word[0]) - 'a';

    return 26;
}

// Check whether a file is already present in database
int is_file_present(HashNode *hash_table[], char *filename)
{
    for (int i = 0; i < SIZE; i++)
    {
        if (hash_table[i] == NULL)
            continue;

        MainNode *main_temp = hash_table[i]->link;

        while (main_temp != NULL)
        {
            SubNode *sub_temp = main_temp->sub_link;

            while (sub_temp != NULL)
            {
                if (strcmp(sub_temp->file_name, filename) == 0)
                    return SUCCESS;

                sub_temp = sub_temp->link;
            }

            main_temp = main_temp->link;
        }
    }

    return FAILURE;
}

int create_database(FileNode *head, HashNode *hash_table[])
{
    FileNode *file_temp = head;
    int processed = 0;

    while (file_temp != NULL)
    {
        // Check duplicate file in database
        if (is_file_present(hash_table, file_temp->file_name) == SUCCESS)
        {
            printf("%s: Already present in database. Skipping.\n",
                   file_temp->file_name);

            file_temp = file_temp->link;
            continue;
        }

        // Check filename length
        if (strlen(file_temp->file_name) >= 50)
        {
            printf("Filename is too long: %s\n", file_temp->file_name);
            return FAILURE;
        }

        FILE *fptr = fopen(file_temp->file_name, "r");

        if (fptr == NULL)
        {
            printf("Unable to open %s\n", file_temp->file_name);
            return FAILURE;
        }

        char word[50];

        while (fscanf(fptr, "%49s", word) == 1)
        {
            // Convert word into lowercase
            for (int i = 0; word[i] != '\0'; i++)
            {
                word[i] = tolower((unsigned char)word[i]);
            }

            int index = hash_function(word);

            // Create hash node
            if (hash_table[index] == NULL)
            {
                HashNode *new_hash = malloc(sizeof(HashNode));

                if (new_hash == NULL)
                {
                    fclose(fptr);
                    return FAILURE;
                }

                new_hash->index = index;
                new_hash->link = NULL;
                hash_table[index] = new_hash;
            }

            // Search word in main linked list
            MainNode *temp = hash_table[index]->link;

            while (temp != NULL)
            {
                if (strcmp(temp->word, word) == 0)
                    break;

                temp = temp->link;
            }

            if (temp != NULL)
            {
                // Word already exists
                SubNode *sub = temp->sub_link;

                while (sub != NULL)
                {
                    if (strcmp(sub->file_name, file_temp->file_name) == 0)
                        break;

                    sub = sub->link;
                }

                if (sub != NULL)
                {
                    sub->file_count++;
                }
                else
                {
                    SubNode *new_sub = malloc(sizeof(SubNode));

                    if (new_sub == NULL)
                    {
                        fclose(fptr);
                        return FAILURE;
                    }

                    strcpy(new_sub->file_name, file_temp->file_name);
                    new_sub->file_count = 1;

                    new_sub->link = temp->sub_link;
                    temp->sub_link = new_sub;

                    temp->word_count++;
                }
            }
            else
            {
                // Create new main node
                MainNode *new_main = malloc(sizeof(MainNode));

                if (new_main == NULL)
                {
                    fclose(fptr);
                    return FAILURE;
                }

                strcpy(new_main->word, word);
                new_main->word_count = 1;

                // Create sub node
                SubNode *new_sub = malloc(sizeof(SubNode));

                if (new_sub == NULL)
                {
                    free(new_main);
                    fclose(fptr);
                    return FAILURE;
                }

                strcpy(new_sub->file_name, file_temp->file_name);
                new_sub->file_count = 1;
                new_sub->link = NULL;

                new_main->sub_link = new_sub;

                // Insert main node
                new_main->link = hash_table[index]->link;
                hash_table[index]->link = new_main;
            }
        }

        fclose(fptr);

        processed++;
        file_temp = file_temp->link;
    }

    if (processed == 0)
    {
        printf("No new files to process.\n");
        return FAILURE;
    }

    return SUCCESS;
}
