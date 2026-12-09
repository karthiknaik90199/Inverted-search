#include "inverted_index.h"

int load_database(HashNode *hash_table[], char *filename)
{
    FILE *fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Unable to open backup file\n");
        return FAILURE;
    }

    char line[1024];
    int loaded = 0;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        // Read hash index
        char *token = strtok(line, ";\r\n");

        if (token == NULL || token[0] != '#')
            continue;

        int index = atoi(token + 1);

        if (index < 0 || index >= SIZE)
        {
            printf("Invalid hash index in backup file\n");
            fclose(fp);
            return FAILURE;
        }

        // Read word
        token = strtok(NULL, ";\r\n");

        if (token == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        MainNode *new_main = malloc(sizeof(MainNode));

        if (new_main == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        strcpy(new_main->word, token);

        // Read number of files containing the word
        token = strtok(NULL, ";\r\n");

        if (token == NULL)
        {
            free(new_main);
            fclose(fp);
            return FAILURE;
        }

        new_main->word_count = atoi(token);
        new_main->sub_link = NULL;
        new_main->link = NULL;

        // Create hash node if it does not exist
        if (hash_table[index] == NULL)
        {
            hash_table[index] = malloc(sizeof(HashNode));

            if (hash_table[index] == NULL)
            {
                free(new_main);
                fclose(fp);
                return FAILURE;
            }

            hash_table[index]->index = index;
            hash_table[index]->link = NULL;
        }

        // Insert main node into the bucket
        if (hash_table[index]->link == NULL)
        {
            hash_table[index]->link = new_main;
        }
        else
        {
            MainNode *temp = hash_table[index]->link;

            while (temp->link != NULL)
                temp = temp->link;

            temp->link = new_main;
        }

        // Read filename and word frequency pairs
        SubNode *last_sub = NULL;

        while ((token = strtok(NULL, ";\r\n")) != NULL)
        {
            SubNode *new_sub = malloc(sizeof(SubNode));

            if (new_sub == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            if (strlen(token) >= sizeof(new_sub->file_name))
            {
                free(new_sub);
                fclose(fp);
                return FAILURE;
            }

            strcpy(new_sub->file_name, token);

            token = strtok(NULL, ";\r\n");

            if (token == NULL)
            {
                free(new_sub);
                fclose(fp);
                return FAILURE;
            }

            new_sub->file_count = atoi(token);
            new_sub->link = NULL;

            if (last_sub == NULL)
                new_main->sub_link = new_sub;
            else
                last_sub->link = new_sub;

            last_sub = new_sub;
        }

        loaded = 1;
    }

    fclose(fp);

    if (!loaded)
    {
        printf("Backup file contains no database records\n");
        return FAILURE;
    }

    return SUCCESS;
}
