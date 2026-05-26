/* create.c
   Functions related to database creation
*/

#include "inverted.h"

/* hash table */
mainnode_t *DataBaseHead[HASH_SIZE] = {NULL};

/* flag to check database already created or not */
int db_created = 0;

/* function to get bucket index */
int bucket_index_from_word(const char *word)
{
    char ch = tolower(word[0]);

    if (ch >= 'a' && ch <= 'z')
    {
        return ch - 'a';
    }

    return 26;
}

/* remove special characters and convert into lowercase */
void normalize_word(char *dest, const char *src)
{
    int j = 0;

    for (int i = 0; src[i] != '\0'; i++)
    {
        if (isalnum((unsigned char)src[i]))
        {
            dest[j++] = tolower((unsigned char)src[i]);
        }
    }

    dest[j] = '\0';
}

/* insert filename into linked list */
int insert_filename(filenames_t **head, const char *fname)
{
    filenames_t *temp = *head;

    /* check duplicate file */
    while (temp)
    {
        if (strcmp(temp->filename, fname) == 0)
        {
            return 1;
        }

        temp = temp->link;
    }

    filenames_t *new = malloc(sizeof(filenames_t));

    if (new == NULL)
    {
        return -1;
    }

    strcpy(new->filename, fname);
    new->link = NULL;

    /* insert first node */
    if (*head == NULL)
    {
        *head = new;
        return 0;
    }

    temp = *head;

    while (temp->link)
    {
        temp = temp->link;
    }

    temp->link = new;

    return 0;
}

/* check file exists and not empty */
int is_file_exist_and_not_empty(const char *fname)
{
    FILE *fp = fopen(fname, "r");

    if (fp == NULL)
    {
        return 1;
    }

    fseek(fp, 0, SEEK_END);

    int size = ftell(fp);

    fclose(fp);

    if (size == 0)
    {
        return 2;
    }

    return 0;
}

/* validate all files */
int validate_filenames(filenames_t **file_head, char **argv)
{
    int i = 1;
    int count = 0;

    while (argv[i])
    {
        char *fname = argv[i];

        /* check extension */
        char *ext = strrchr(fname, '.');

        if (ext == NULL || strcmp(ext, ".txt") != 0)
        {
            printf("%s -> Invalid file extension\n", fname);
            i++;
            continue;
        }

        int status = is_file_exist_and_not_empty(fname);

        if (status == 1)
        {
            printf("%s -> File not found\n", fname);
        }
        else if (status == 2)
        {
            printf("%s -> File is empty\n", fname);
        }
        else
        {
            int ret = insert_filename(file_head, fname);

            if (ret == 1)
            {
                printf("%s -> Duplicate file\n", fname);
            }
            else if (ret == 0)
            {
                printf("%s -> Valid file\n", fname);
                count++;
            }
        }

        i++;
    }

    return count;
}

/* create main node */
mainnode_t *create_word_node(const char *word)
{
    mainnode_t *new = malloc(sizeof(mainnode_t));

    if (new == NULL)
    {
        return NULL;
    }

    strcpy(new->word, word);

    new->file_count = 0;
    new->link = NULL;
    new->tlink = NULL;

    return new;
}

/* create sub node */
subnode_t *create_subnode(const char *fname)
{
    subnode_t *new = malloc(sizeof(subnode_t));

    if (new == NULL)
    {
        return NULL;
    }

    strcpy(new->f_name, fname);

    new->word_count = 1;
    new->link = NULL;

    return new;
}

/* search word node */
mainnode_t *find_wordnode(mainnode_t *head, const char *word)
{
    while (head)
    {
        if (strcmp(head->word, word) == 0)
        {
            return head;
        }

        head = head->link;
    }

    return NULL;
}

/* search subnode */
subnode_t *find_subnode(subnode_t *head, const char *fname)
{
    while (head)
    {
        if (strcmp(head->f_name, fname) == 0)
        {
            return head;
        }

        head = head->link;
    }

    return NULL;
}

/* scan file and create database */
int scan_createDB(mainnode_t *DB_head[], const char *fname)
{
    FILE *fp = fopen(fname, "r");

    if (fp == NULL)
    {
        return -1;
    }

    char word[WORD_SIZE];
    int index = 0;
    int ch;

    while ((ch = fgetc(fp)) != EOF)
    {
        if (isalnum((unsigned char)ch))
        {
            if (index < WORD_SIZE - 1)
            {
                word[index++] = tolower((unsigned char)ch);
            }
        }
        else
        {
            if (index > 0)
            {
                word[index] = '\0';

                int bucket = bucket_index_from_word(word);

                mainnode_t *mnode = find_wordnode(DB_head[bucket], word);

                /* create new word node */
                if (mnode == NULL)
                {
                    mnode = create_word_node(word);

                    mnode->link = DB_head[bucket];
                    DB_head[bucket] = mnode;
                }

                subnode_t *snode = find_subnode(mnode->tlink, fname);

                /* word already present in same file */
                if (snode)
                {
                    snode->word_count++;
                }
                else
                {
                    subnode_t *newsub = create_subnode(fname);

                    newsub->link = mnode->tlink;
                    mnode->tlink = newsub;

                    mnode->file_count++;
                }

                index = 0;
            }
        }
    }

    fclose(fp);

    return 0;
}

/* create database using all files */
int create_DB(mainnode_t *DB_head[], filenames_t *file_head)
{
    filenames_t *temp = file_head;

    while (temp)
    {
        int ret = scan_createDB(DB_head, temp->filename);

        if (ret != 0)
        {
            printf("Failed to process %s\n", temp->filename);
        }

        temp = temp->link;
    }

    return 0;
}