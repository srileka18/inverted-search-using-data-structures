/*
   Name : Srileka R
   Date : 17.10.2025
   Description : Inverted Search project using data structures for efficient word searching in the files.
*/

#include <stdio.h>
#include <stdlib.h>
#include "inverted_search.h"

int main(int argc, char *argv[])
{
    main_node *head_array[27] = {NULL};   // Initialize hash table to NULL
    char *valid_files[argc];             // Array to store valid files from command line arguments
    int valid_count = read_and_validate_files(argc, argv, valid_files,head_array); // Validate files
    
    int choice; // Variable to store user menu choice

    while(choice != 6)
    {
        // Display menu
        printf("\n------------------------------------------\n");
        printf("          INVERTED SEARCH MENU\n");
        printf("------------------------------------------\n");
        printf("1. Create Database\n");
        printf("2. Search Database\n");
        printf("3. Display Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("------------------------------------------\n");

        printf("Enter your option : ");
        scanf("%d", &choice);            // Read user choice

        switch (choice)
        {
            case 1:
            {
                // if user not added that file in database then call create database
                if (valid_count > 0)
                create_database(head_array, valid_files, valid_count);
                break;
            }
            case 2:
                search_database(head_array); // Search word in database
                break;
            case 3:
                display_database(head_array); // Display entire database
                break;
            case 4:
                save_database(head_array); // Save database
                break;
            case 5:
                update_database(head_array); // update database
                break;
            case 6:
                printf("Exiting program...\n"); // Exit program
                break;
            default:
                printf("Invalid option. Please try again.\n"); 
        }

    }              
    return SUCCESS;                             
}
