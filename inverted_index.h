#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 27

// Return status
#define SUCCESS 0
#define FAILURE -1
#define DATA_NOT_FOUND -2
#define FILE_EMPTY -3

// Structure for file list
typedef struct file_node
{
    char file_name[50];
    struct file_node *link;
} FileNode;

// Structure for sub-node
typedef struct sub_node
{
    int file_count;
    char file_name[50];
    struct sub_node *link;
} SubNode;

// Structure for main node
typedef struct main_node
{
    int word_count;
    char word[50];
    SubNode *sub_link;
    struct main_node *link;
} MainNode;

// Structure for hash table
typedef struct hash_table
{
    int index;
    MainNode *link;
} HashNode;

// Hash function
int hash_function(char *word);

// File validation functions
int validate_extension(char *filename);
int validate_file(char *filename);
int check_empty_file(char *filename);
int check_duplicate(char *filename, FileNode *head);

// Database operations
int create_database(FileNode *head, HashNode *hash_table[]);
int display_database(HashNode *hash_table[]);
int search_database(HashNode *hash_table[], char *word);
int update_database(HashNode *hash_table[]);
int save_database(HashNode *hash_table[]);
int load_database(HashNode *hash_table[], char *filename);

#endif
