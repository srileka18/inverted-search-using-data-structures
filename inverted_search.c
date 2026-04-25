#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "inverted_search.h"

int isDatabaseCreated = 0, isDatabaseUpdated = 0; // flags to check database creation and updates 

/* Function to read Command line arguments */
int read_and_validate_files(int argc, char *argv[], char *valid_files[], main_node *head_array[INDEX_SIZE])
{
    int count = 0; // Count of valid new files

    for (int i = 1; i < argc; i++) // Loop through all CLA arguments
    {
        int len = strlen(argv[i]); // Get length of filename

        if (len < 4 || strcmp(argv[i] + len - 4, ".txt") != 0) // Check .txt extension present in file or not
        {
            printf("Skipping -> Not a .txt file: %s\n", argv[i]); // Print message
            continue; // move to next iteration ,skip invalid file
        }

        FILE *fp = fopen(argv[i], "r"); // Try to open file in reading mode
        if (!fp) // Check if file exists
        {
            printf("Cannot open file: %s\n", argv[i]); // Print error message
            continue; // move to next iteration,skip if file not found
        }
        // check if file is a backup file whether it starts with '#' or not
        char firstChar = fgetc(fp); // Read first character
        if (firstChar == '#') // If it is a backup file
        {
            printf("Skipping backup file: %s\n", argv[i]); // Print message
            fclose(fp); // Close the file
            continue; // come out of iteration and move to next iteration 
        }
        fseek(fp, 0, SEEK_END); // Move to end to check size
        int size = ftell(fp); // Get file size
        fclose(fp); // close file
        if (size == 0) // Check if file is empty
        {
            printf("Skipping empty file: %s\n", argv[i]); // Print message
            continue; // Skip empty file
        }

        int duplicate = 0; // Check for duplicates in CLA files
        for (int j = 0; j < count; j++) // loop untill count  
        {
            if (strcmp(argv[i], valid_files[j]) == 0) // Compare filename
            {
                duplicate = 1; // make as duplicate
                printf("Skipping duplicate file in arguments: %s\n", argv[i]); // Print message
                break;  // stop checking and come out of loop
            }
        }

        if (duplicate == 0) // If file is valid and new
            valid_files[count++] = argv[i]; // add to valid files 
    }

    if (count == 0) // If no valid files return failure
    {
        printf("No new valid files found to process.\n"); // Print message
        return FAILURE;
    }
    else
    {
        printf("\nNew valid files to process:\n"); 
        for (int i = 0; i < count; i++) // Loop through valid files
            printf("  %s\n", valid_files[i]); // Print each file
    }

    return count; // Return valid files count
}

/* Function to Convert string to lowercase */
void to_lowercase(char *str) 
{
    for (int i = 0; str[i]; i++) // Loop through all characters
        str[i] = tolower(str[i]); // Convert each char
}

/* Get index 0-25 for a-z, 26 for special characters */
int get_index(char *word) 
{
    char ch = tolower(word[0]); // Convert first char to lowercase
    if (ch >= 'a' && ch <= 'z') // If letter a-z
        return ch - 'a'; // Return 0-25
    else
        return 26; // Special characters
}

/* Insert word into main and sub linked lists*/
void insert_word(main_node *head_array[INDEX_SIZE], char *word, char *file_name) 
{
    int index = get_index(word); // Get index for word
    main_node *m_ptr = head_array[index]; // Start at head of main node
    main_node *prev = NULL; // Previous pointer

    while (m_ptr) // Traverse main list
    {
        if (strcmp(m_ptr->word, word) == 0) // Word exists
            break; // Stop search
        prev = m_ptr; // Update prev
        m_ptr = m_ptr->Mlink; // Next main node
    }

    if (m_ptr == NULL) // Word not found
    {
        m_ptr = malloc(sizeof(main_node)); // Allocate main node
        strcpy(m_ptr->word, word); // Copy word
        m_ptr->file_count = 0; // Initialize file count
        m_ptr->sub_link = NULL; // Init sub-list
        m_ptr->Mlink = NULL; // Init next main node

        if (prev == NULL) // Insert at head
            head_array[index] = m_ptr; // Update head
        else
            prev->Mlink = m_ptr; // Insert after prev
    }

    sub_node *s_ptr = m_ptr->sub_link; // Start sub-list
    sub_node *s_prev = NULL; // Previous sub-node

    while (s_ptr) // Traverse sub-list
    {
        if (strcmp(s_ptr->file_name, file_name) == 0) // File exists
        {
            s_ptr->word_count++; // Increment word count
            return; 
        }
        s_prev = s_ptr; // Update prev
        s_ptr = s_ptr->sub_link; // Next sub-node
    }

    sub_node *new_sub = malloc(sizeof(sub_node)); // Allocate sub-node
    strcpy(new_sub->file_name, file_name); // Copy file name
    new_sub->word_count = 1; // First occurrence
    new_sub->sub_link = NULL; // Initializing next

    if (s_prev == NULL) // First sub-node
        m_ptr->sub_link = new_sub; // Link to main node
    else
        s_prev->sub_link = new_sub; // Link after prev

    m_ptr->file_count++; // Increment file count for new file
}

/* Create database from given files */
int create_database(main_node *head_array[INDEX_SIZE], char *argv[], int argc) 
{
    // if database already created print message cannot create again 
    if (isDatabaseCreated == 1)
    {
        printf("\nERROR: Database already created. Cannot create again.\n");
        return FAILURE;
    }

    /*if (isDatabaseUpdated == 1)
    {
        printf("\nERROR: Database already updated. Cannot create after update.\n");
        return FAILURE;
    }*/

    for (int i = 0; i < argc; i++) // Loop through files
    {
        FILE *fp = fopen(argv[i], "r"); // Open file
        if (!fp) // checking if file found or not
        {
            printf("Unable to open file: %s\n", argv[i]); // Print error
            continue; // skip file and move to next iteration
        }

        char ch,word[50]; // declaring string to store word in character 
        int j = 0; // Index in word

        while ((ch = fgetc(fp)) != EOF) // Read character by character until loop reaches end of line
        {
            if (isalnum(ch)) // check it is alphanumeric
                word[j++] = tolower(ch); // convert into lowercase Add to word

            else if (j > 0) // Word ended
            {
                word[j] = '\0'; // add null character terminate word
                insert_word(head_array, word, argv[i]); // Insert into database
                j = 0; // Reset index
            }
        }

        if (j > 0) // Last word if no space
        {
            word[j] = '\0'; // add null character terminate word
            insert_word(head_array, word, argv[i]); // insert word by call function
        }

        fclose(fp); // Close file
    }
    printf("Database created successfully\n");
    isDatabaseCreated = 1;
    return SUCCESS; 
}

/* Function to search word in database */
int search_database(main_node *head_array[INDEX_SIZE]) 
{
    char word[50]; // to store input word
    printf("Enter the word to search: "); 
    scanf("%s", word); // read word from user

    to_lowercase(word); // convert to lowercase for case-insensitive search
    int index = get_index(word); // get index based on first letter

    main_node *m_ptr = head_array[index]; // head pointer to main list

    while (m_ptr) // traverse main list
    {
        if (strcmp(m_ptr->word, word) == 0) // if word matches
        {
            printf("\n%-8s %-20s %-15s %-50s\n","Index", "Word", "File_Count", "File Details"); 

            // print word details
            printf("%-9d %-20s %-15d ",index, m_ptr->word, m_ptr->file_count);

            sub_node *s_ptr = m_ptr->sub_link; // pointer to sub-node
            while (s_ptr) // traverse sub-list
            {
                printf("%s --> %d %s", 
                       s_ptr->file_name, s_ptr->word_count,(s_ptr->word_count > 1) ? "times" : "time"); // print file name and count

                s_ptr = s_ptr->sub_link; // next sub-node
                if (s_ptr)
                    printf(", "); // separate with comma if more files
            }
            return SUCCESS; // return success if word found
        }
        m_ptr = m_ptr->Mlink; // move to next main node
    }

    printf("\n%s was not found in database.\n", word); // print not found message
    return FAILURE; 
}


/* Function to display database */
int display_database(main_node *head_array[INDEX_SIZE]) 
{
    int flag = 0; // flag to check if database is empty
    printf("%-8s %-20s %-15s %-50s\n", "Index", "Word", "File_Count", "File Details"); // header
   
    for (int i = 0; i < INDEX_SIZE; i++) // loop through all indices
    {
        main_node *m_ptr = head_array[i]; // get main node from head array
        while (m_ptr) // traverse main list
        {
            flag = 1; // database not empty

            // print index, word, and file count
            printf("%-9d %-20s %-15d ", i, m_ptr->word, m_ptr->file_count);

            sub_node *s_ptr = m_ptr->sub_link; // pointer to sub-list
            while (s_ptr) // traverse sub-list
            {
                // print file name and word appearing count
                printf("%s --> %d %s", s_ptr->file_name, s_ptr->word_count,(s_ptr->word_count > 1) ? "times" : "time");

                s_ptr = s_ptr->sub_link; // move to next sub-node
                if (s_ptr)
                    printf(", "); // separate files with comma
            }
            printf("\n");
            m_ptr = m_ptr->Mlink; // move to next main node
        }
    }

    if (!flag) // if database is empty
    {
        printf("\nDatabase is empty. No data to display.\n"); 
        return FAILURE; 
    }
    return SUCCESS; 
}

/* Function to Save database to a file */
int save_database(main_node *head_array[INDEX_SIZE]) 
{
    char filename[20]; // string to store file name
    printf("Enter the file name you want to save:");
    scanf("%s", filename); // read the file name

    // calculate length of file name
    int len = strlen(filename);
    // check length is greater than 4 and end with .txt or not
    if (len < 4 || strcmp(filename + len - 4, ".txt") != 0)
    {
        printf("Filename must end with .txt\n");
        return FAILURE;
    }

    FILE *fp = fopen(filename, "w"); // Open file in writing mode
    if (!fp) // checking if file open error or not
    {
        printf("ERROR: Unable to open file for saving.\n"); 
        return FAILURE; 
    }

    // print table header with aligned columns
    fprintf(fp, "#%-6s %-15s %-15s %-25s %-10s\n","Index", "Word", "File_Count", "Filename", "Word_Count");

    for (int i = 0; i < INDEX_SIZE; i++) // loop through hash table
    {
        main_node *m_ptr = head_array[i]; // get main node at index
        while (m_ptr) // traverse main nodes
        {
            sub_node *s_ptr = m_ptr->sub_link; // start sublist of files

            if (s_ptr) // first file printed on same line as word
            {
                fprintf(fp, "#%-6d %-15s %-15d %-25s %-10d\n",i, m_ptr->word, m_ptr->file_count, s_ptr->file_name, s_ptr->word_count);
                s_ptr = s_ptr->sub_link; // move to next file
            }

            while (s_ptr) // remaining files printed on new lines
            {
                fprintf(fp, "%-6s %-15s %-15s %-25s %-10d\n", "", "", "", s_ptr->file_name, s_ptr->word_count); // blanks for alignment
                s_ptr = s_ptr->sub_link; // next file
            }

            m_ptr = m_ptr->Mlink; // move to next word
        }
    }

    fclose(fp); // Close file
    printf("\nDatabase successfully saved to %s\n", filename); // print message
    return SUCCESS; 
}

/* Function to Update database*/
int update_database(main_node *head_array[INDEX_SIZE]) 
{
    // check if database was just created and not updated yet
    if (isDatabaseCreated == 1 && isDatabaseUpdated == 0) 
    {
        printf("ERROR: Update not allowed after database creation.\n"); // print error message
        return FAILURE; // stop function and return failure
    }

    // check if database was already updated before or not
    if (isDatabaseUpdated == 1) 
    {
        printf("ERROR: Database already updated once. Cannot update again.\n"); // print error
        return FAILURE; // stop function and return failure
    }

    char filename[50]; // To store backup filename

    printf("Enter the backup file name to update from: ");  // get input from user which backup file to use
    scanf("%49s", filename); // Read user input

    FILE *fp = fopen(filename, "r"); // Open backup file in read mode
    if (!fp) // If file cannot be opened
    {
        printf("ERROR: Cannot open file '%s'\n", filename); // Print error
        return FAILURE; // exit from function
    }

    char first = fgetc(fp); // Read first character to validate
    if (first != '#') // Check if file is a valid backup
    {
        printf("ERROR: %s is not a valid backup file.\n", filename); // Not valid
        fclose(fp); // Close file
        return FAILURE; // exit from function
    }
    rewind(fp); // Reset file pointer to start

    int isEmpty = 1; // Flag to Check if hash table is empty
    for (int i = 0; i < INDEX_SIZE; i++)
    {
        if (head_array[i] != NULL) // If any data exists
        {
            isEmpty = 0; // Table is not empty
            break; // Stop checking come out of loop
        }
    }

    // If table is not empty, stop update
    if (!isEmpty)
    {
        printf("Update is not possible: Hash table already contains data.\n"); // print message
        fclose(fp); // Close backup file
        return FAILURE; // exit from function
    }

    // Hash table is empty ,restore from backup
    for (int i = 0; i < INDEX_SIZE; i++)
        head_array[i] = NULL; // Reset all heads

    char line[200]; // Buffer to read each line
    while (fgets(line, sizeof(line), fp)) // Read line by line
    {
        if (line[0] != '#') // Skip non-backup lines
            continue; // Move to next line

        int index, file_count, word_count; // Variables to store parsed values
        char word[50], file_name[50]; // Strings to store word and filename

        //checking to read the backup line
        if (sscanf(line, "#%d %49s %d %49s %d", &index, word, &file_count, file_name, &word_count) == 5)
        {
            main_node *m_ptr = head_array[index]; // Pointer to main node
            main_node *prev = NULL; // Previous node

            // Traverse main list to check if word exists
            while (m_ptr)
            {
                if (strcmp(m_ptr->word, word) == 0) // Word exists
                    break; // stop searching come out of loop
                prev = m_ptr; // Update previous
                m_ptr = m_ptr->Mlink; // Next main node
            }

            if (!m_ptr) // If word not found
            {
                m_ptr = malloc(sizeof(main_node)); // Allocate main node
                strcpy(m_ptr->word, word); // Copy word
                m_ptr->file_count = 0; // Initialize file count
                m_ptr->sub_link = NULL; // Initialize sub list
                m_ptr->Mlink = NULL; // Initialize next main node

                if (prev == NULL) // If first node at index
                    head_array[index] = m_ptr; // Set as head
                else
                    prev->Mlink = m_ptr; // Link after previous
            }

            sub_node *new_sub = malloc(sizeof(sub_node)); // Allocate subnode
            strcpy(new_sub->file_name, file_name); // Copy filename
            new_sub->word_count = word_count; // Set word count
            new_sub->sub_link = NULL; // Initialize next pointer

            if (m_ptr->sub_link == NULL) // No subnodes yet
                m_ptr->sub_link = new_sub; // Link first subnode
            else
            {
                sub_node *s_ptr = m_ptr->sub_link; // Traverse sublist
                while (s_ptr->sub_link) // Move to last subnode
                    s_ptr = s_ptr->sub_link; // Next node
                s_ptr->sub_link = new_sub; // Attach new subnode at end
            }

            m_ptr->file_count++; // Increment file count for word
        }
    }

    fclose(fp); // Close backup file
    printf("\nDatabase successfully restored into hash table from %s.\n", filename); 
    isDatabaseUpdated = 1; // set flag that update done
    isDatabaseCreated = 0; // reset create flag
    return SUCCESS;
}
