/* update.c
   Update database with new file
*/

#include "inverted.h"

int update_DB(mainnode_t *DB_head[], const char *newfile)
{
    int status = is_file_exist_and_not_empty(newfile);

    if (status == 1)
    {
        printf("File not found\n");
        return -1;
    }

    if (status == 2)
    {
        printf("File is empty\n");
        return -1;
    }

    int ret = scan_createDB(DB_head, newfile);

    if (ret == 0)
    {
        printf("Database updated successfully\n");
        return 0;
    }

    return -1;
}