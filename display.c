/* display.c
   Display complete database
*/

#include "inverted.h"

void display_DB(mainnode_t *DB_head[])
{
    printf("\n----------- DATABASE -----------\n");

    for (int i = 0; i < HASH_SIZE; i++)
    {
        mainnode_t *temp = DB_head[i];

        while (temp)
        {
            printf("\nWord : %s\n", temp->word);

            subnode_t *s = temp->tlink;

            while (s)
            {
                printf("File : %-15s Count : %d\n",
                        s->f_name,
                        s->word_count);

                s = s->link;
            }

            temp = temp->link;
        }
    }
}