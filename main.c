/* main.c
   Main driver program for Inverted Search Project
*/

#include "inverted.h"

int main(int argc, char *argv[])
{
    /* check command line arguments */
    if (argc < 2)
    {
        printf("Usage: ./a.out file1.txt file2.txt ...\n");
        return 1;
    }

    /* linked list to store valid filenames */
    filenames_t *file_head = NULL;

    /* validate files */
    int valid = validate_filenames(&file_head, argv);

    if (valid <= 0)
    {
        printf("No valid files found\n");
        return 1;
    }

    int choice;
    char input[100];

    while (1)
    {
        printf("\n------ INVERTED SEARCH MENU ------\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Update Database\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");

        printf("Enter your choice : ");

        fgets(input, sizeof(input), stdin);

        choice = atoi(input);

        switch (choice)
        {
            case 1:

                /* prevent multiple database creation */
                if (db_created)
                {
                    printf("Database already created\n");
                    break;
                }

                if (create_DB(DataBaseHead, file_head) == 0)
                {
                    printf("Database created successfully\n");
                    db_created = 1;
                }
                else
                {
                    printf("Database creation failed\n");
                }

                break;

            case 2:

                display_DB(DataBaseHead);
                break;

            case 3:

                printf("Enter word to search : ");

                fgets(input, sizeof(input), stdin);

                /* remove newline */
                input[strcspn(input, "\n")] = '\0';

                search_DB(DataBaseHead, input);

                break;

            case 4:

                printf("Enter filename : ");

                fgets(input, sizeof(input), stdin);

                input[strcspn(input, "\n")] = '\0';

                update_DB(DataBaseHead, input);

                break;

            case 5:

                if (save_DB_to_file(DataBaseHead, DATABASE_FILE) == 0)
                {
                    printf("Database saved successfully\n");
                }
                else
                {
                    printf("Failed to save database\n");
                }

                break;

            case 6:

                /* free database memory */
                free_database(DataBaseHead);

                /* free filename linked list */
                while (file_head)
                {
                    filenames_t *temp = file_head;
                    file_head = file_head->link;
                    free(temp);
                }

                printf("Exit successful\n");

                return 0;

            default:

                printf("Invalid input\n");
        }
    }

    return 0;
}