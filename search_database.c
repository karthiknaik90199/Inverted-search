#include "inverted_index.h"

int search_database(HashNode *hash_table[], char *word)
{
    // Step 1: Convert search word to lowercase
    for (int i = 0; word[i] != '\0'; i++)
    {
        word[i] = tolower((unsigned char)word[i]);
    }

    // Step 2: Calculate hash index
    int index = hash_function(word);

    if (index < 0 || index >= SIZE)
        return FAILURE;

    // Step 3: Check whether hash index is empty
    if (hash_table[index] == NULL)
    {
        printf("\nWord '%s' not found.\n", word);
        return DATA_NOT_FOUND;
    }

    // Step 4: Traverse main linked list
    MainNode *temp = hash_table[index]->link;

    while (temp != NULL)
    {
        if (strcmp(temp->word, word) == 0)
        {
            printf("\n================ INVERTED SEARCH ========================+\n");
            printf("|                                                          |\n");
            printf("+-------+----------+------------+-------------+------------+\n");
            printf("| Index | Word     | File Count | File Name   | Word Count |\n");
            printf("+-------+----------+------------+-------------+------------+\n");

            // Step 5: Traverse sub linked list
            SubNode *sub = temp->sub_link;

            while (sub != NULL)
            {
                printf("| %-5d | %-8s | %-10d | %-11s | %-10d |\n",
                       index,
                       temp->word_count ? temp->word : "",
                       temp->word_count,
                       sub->file_name,
                       sub->file_count);

                sub = sub->link;
            }

            printf("+-------+----------+------------+-------------+------------+\n");

            return SUCCESS;
        }

        temp = temp->link;
    }

    printf("\nWord '%s' not found.\n", word);

    return DATA_NOT_FOUND;
}
