#include "inverted_index.h"

int display_database(HashNode *hash_table[])
{
    int empty = 1;

    printf("\n+==========================================================+\n");
    printf("|                    INVERTED SEARCH                       |\n");
    printf("+-------+----------+------------+-------------+------------+\n");
    printf("| Index | Word     | File Count | File Name   | Word Count |\n");
    printf("+-------+----------+------------+-------------+------------+\n");

    // Traverse hash table
    for (int i = 0; i < SIZE; i++)
    {
        if (hash_table[i] == NULL)
            continue;

        // Traverse main linked list
        MainNode *temp = hash_table[i]->link;

        while (temp != NULL)
        {
            // Traverse sub linked list
            SubNode *sub = temp->sub_link;

            while (sub != NULL)
            {
                empty = 0;

                printf("| %-5d | %-8s | %-10d | %-11s | %-10d |\n",
                       i,
                       temp->word,
                       temp->word_count,
                       sub->file_name,
                       sub->file_count);

                sub = sub->link;
            }

            temp = temp->link;
        }
    }

    printf("+-------+----------+------------+-------------+------------+\n");

    if (empty)
    {
        printf("Database is empty\n");
        return FAILURE;
    }

    return SUCCESS;
}
