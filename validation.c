#include "inverted_index.h"

// Validate .txt extension
int validate_extension(char *filename)
{
    char *ext = strrchr(filename, '.');

    if (ext == NULL || strcmp(ext, ".txt") != 0)
        return FAILURE;

    return SUCCESS;
}

// Validate file accessibility
int validate_file(char *filename)
{
    FILE *fp = fopen(filename, "r");

    if (fp == NULL)
        return FAILURE;

    fclose(fp);

    return SUCCESS;
}

// Check whether file is empty
int check_empty_file(char *filename)
{
    FILE *fp = fopen(filename, "r");

    if (fp == NULL)
        return FAILURE;

    fseek(fp, 0, SEEK_END);

    long size = ftell(fp);

    fclose(fp);

    return size > 0 ? SUCCESS : FILE_EMPTY;
}

// Check duplicate filename using linked list
int check_duplicate(char *filename, FileNode *head)
{
    FileNode *temp = head;

    while (temp != NULL)
    {
        if (strcmp(filename, temp->file_name) == 0)
            return FAILURE;

        temp = temp->link;
    }

    return SUCCESS;
}
