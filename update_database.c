#include "inverted_index.h"

int update_database(HashNode *hash_table[])
{
    char filename[50];

    // Step 1: Ask for new input file
    printf("Enter the fileName: ");
    scanf("%49s", filename);

    // Step 2: Validate extension
    if (validate_extension(filename) == FAILURE)
    {
        printf("Invalid file extension\n");
        return FAILURE;
    }

    // Step 3: Validate file
    if (validate_file(filename) == FAILURE)
    {
        printf("File does not exist or cannot be opened\n");
        return FAILURE;
    }

    // Step 4: Check empty file
    if (check_empty_file(filename) != SUCCESS)
    {
        printf("File is empty or invalid\n");
        return FAILURE;
    }

    // Step 5: Check duplicate filename
    for (int i = 0; i < SIZE; i++)
    {
        if (hash_table[i] == NULL)
            continue;

        MainNode *main_node = hash_table[i]->link;

        while (main_node != NULL)
        {
            SubNode *sub_node = main_node->sub_link;

            while (sub_node != NULL)
            {
                if (strcmp(sub_node->file_name, filename) == 0)
                {
                    printf("File already exists in database\n");
                    return FAILURE;
                }

                sub_node = sub_node->link;
            }

            main_node = main_node->link;
        }
    }

    // Step 6: Create temporary FileNode
    FileNode *new_file = malloc(sizeof(FileNode));

    if (new_file == NULL)
    {
        printf("Memory allocation failed\n");
        return FAILURE;
    }

    strcpy(new_file->file_name, filename);
    new_file->link = NULL;

    // Step 7: Insert new file into existing database
    if (create_database(new_file, hash_table) == SUCCESS)
    {
        free(new_file);

        printf("\n[SUCCESS] Database updated successfully.\n");
        return SUCCESS;
    }

    free(new_file);

    printf("Database update failed\n");
    return FAILURE;
}
