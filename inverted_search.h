#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>   

#define INDEX_SIZE 27   //define macro for index size which contains 26 alphabets and 1 special character
#define SUCCESS 1
#define FAILURE 0

// Sub-node stores file information for each word
typedef struct sub_node
{
    int word_count;                   // Number of times word occurs 
    char file_name[50];               // to store file name
    struct sub_node *sub_link;        // self defined structure pointer to next sub-node
} sub_node;

// Main-node stores word and links to sub-nodes
typedef struct main_node
{
    int file_count;                   // Number of files in which word appears
    char word[100];                   // to store word
    struct main_node *Mlink;          // self defined structure pointer to next main-node
    sub_node *sub_link;               // Pointer to first sub-node
} main_node;

/* Function to Validate all command-line arguments*/
int read_and_validate_files(int argc, char *argv[], char *valid_files[], main_node *head_array[INDEX_SIZE]);

/* Function to Create database from valid files*/
int create_database(main_node *hash_table[INDEX_SIZE], char *argv[], int argc);

/* Function to display database*/
int display_database(main_node *hash_table[INDEX_SIZE]);

/* Function to search word in the database*/
int search_database(main_node *hash_table[INDEX_SIZE]);

/* Function to Update database*/
int update_database(main_node *hash_table[INDEX_SIZE]);

/* Function to Save database*/
int save_database(main_node *hash_table[INDEX_SIZE]);

/* Function to Convert string to lowercase*/
void to_lowercase(char *str);

/* Function to get hash index in table based on first character of word*/
int get_index(char *word);

/* Function to insert word*/
void insert_word(main_node *head_array[INDEX_SIZE], char *word, char *file_name);

#endif