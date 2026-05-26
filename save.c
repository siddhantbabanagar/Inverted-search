/* save.c
   Save database into file
*/

#include "inverted.h"

/* save database */
int save_DB_to_file(mainnode_t *DB_head[], const char *out_filename)
{
    FILE *fp = fopen(out_filename, "w");

    if (fp == NULL)
    {
        return -1;
    }

    for (int i = 0; i < HASH_SIZE; i++)
    {
        mainnode_t *temp = DB_head[i];

        while (temp)
        {
            fprintf(fp, "%s ", temp->word);

            subnode_t *s = temp->tlink;

            while (s)
            {
                fprintf(fp,
                        "%s:%d ",
                        s->f_name,
                        s->word_count);

                s = s->link;
            }

            fprintf(fp, "\n");

            temp = temp->link;
        }
    }

    fclose(fp);

    return 0;
}

/* free complete database */
void free_database(mainnode_t *DB_head[])
{
    for (int i = 0; i < HASH_SIZE; i++)
    {
        mainnode_t *temp = DB_head[i];

        while (temp)
        {
            mainnode_t *mtemp = temp;

            subnode_t *s = temp->tlink;

            while (s)
            {
                subnode_t *stemp = s;
                s = s->link;
                free(stemp);
            }

            temp = temp->link;

            free(mtemp);
        }

        DB_head[i] = NULL;
    }
}