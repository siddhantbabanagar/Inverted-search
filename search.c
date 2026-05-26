/* search.c
   Search word in database
*/

#include "inverted.h"

void search_DB(mainnode_t *DB_head[], const char *query)
{
    if (query == NULL || query[0] == '\0')
    {
        printf("Invalid search word\n");
        return;
    }

    char word[WORD_SIZE];

    normalize_word(word, query);

    int index = bucket_index_from_word(word);

    mainnode_t *temp = DB_head[index];

    while (temp)
    {
        if (strcmp(temp->word, word) == 0)
        {
            printf("\nWord found\n");

            subnode_t *s = temp->tlink;

            while (s)
            {
                printf("File : %s  Count : %d\n",
                        s->f_name,
                        s->word_count);

                s = s->link;
            }

            return;
        }

        temp = temp->link;
    }

    printf("Word not found\n");
}