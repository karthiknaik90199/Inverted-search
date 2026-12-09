#include "inverted_index.h"

int main(int argc, char *argv[])
{
    // Initialize hash table
    HashNode *hash_table[SIZE] = {NULL};

    FileNode *file_head = NULL;

    int choice;
    char word[50];
    char backup_file[50];

    // Step 1: Load backup database
    printf("Enter Backup file with (.txt extension): ");
    scanf("%49s", backup_file);

    if (validate_extension(backup_file) == SUCCESS)
    {
        if (validate_file(backup_file) == SUCCESS)
        {
            if (load_database(hash_table, backup_file) == SUCCESS)
                printf("Loading is successfully completed.\n");
            else
                printf("Unable to load backup database.\n");
        }
        else
        {
            printf("Backup file does not exist.\n");
        }
    }
    else
    {
        printf("Invalid backup file extension.\n");
    }

    // Step 2: Validate input files
    for (int i = 1; i < argc; i++)
    {
        if (validate_extension(argv[i]) == FAILURE)
        {
            printf("%s: Invalid extension\n", argv[i]);
            continue;
        }

        if (validate_file(argv[i]) == FAILURE)
        {
            printf("%s: File not accessible\n", argv[i]);
            continue;
        }

        if (check_empty_file(argv[i]) == FAILURE)
        {
            printf("%s: Empty file\n", argv[i]);
            continue;
        }

        if (check_duplicate(argv[i], file_head) == FAILURE)
        {
            printf("%s: Duplicate file\n", argv[i]);
            continue;
        }

        // Add filename to valid file linked list
        FileNode *new_node = malloc(sizeof(FileNode));

        if (new_node == NULL)
        {
            printf("Memory allocation failed\n");
            return FAILURE;
        }

        strcpy(new_node->file_name, argv[i]);
        new_node->link = file_head;
        file_head = new_node;

        printf("%s: Validation successful\n", argv[i]);
    }

    // Step 3: Menu
    while (1)
    {
    
        printf("\n1. Create Database");
        printf("\n2. Display Database");
        printf("\n3. Search Database");
        printf("\n4. Update Database");
        printf("\n5. Save Database");
        printf("\n6. Exit");

        printf("\n\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
            break;

        switch (choice)
        {
            case 1:
                if (file_head == NULL)
                {
                    printf("No valid input files available.\n");
                    break;
                }

                if (create_database(file_head, hash_table) == SUCCESS)
                    printf("\n[SUCCESS] Database created successfully.\n");

                break;

            case 2:
                display_database(hash_table);
                break;

            case 3:
                printf("Enter word to search: ");
                scanf("%49s", word);

                search_database(hash_table, word);
                break;

            case 4:
                update_database(hash_table);
                break;

            case 5:
                save_database(hash_table);
                break;

            case 6:
                printf("\nExiting Inverted Search...\n");
                printf("Thank you for using Inverted Search!\n");
                return SUCCESS;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return SUCCESS;
}
