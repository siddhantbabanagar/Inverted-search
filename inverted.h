/* inverted.h
   Header file for Inverted Search Project
*/

#ifndef INVERTED_H
#define INVERTED_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORD_SIZE 30
#define FNAME_SIZE 50
#define HASH_SIZE 27

#define DATABASE_FILE "database.txt"

/* sub node */
typedef struct sub
{
    int word_count;
    char f_name[FNAME_SIZE];
    struct sub *link;

} subnode_t;

/* filename linked list */
typedef struct file
{
    char filename[FNAME_SIZE];
    struct file *link;

} filenames_t;

/* main node */
typedef struct mainnode
{
    int file_count;
    char word[WORD_SIZE];

    struct mainnode *link;
    struct sub *tlink;

} mainnode_t;

/* global hash table */
extern mainnode_t *DataBaseHead[HASH_SIZE];

/* database creation flag */
extern int db_created;

/* utility functions */
int bucket_index_from_word(const char *word);
void normalize_word(char *dest, const char *src);

/* validation functions */
int validate_filenames(filenames_t **file_head, char **argv);
int insert_filename(filenames_t **head, const char *fname);
int is_file_exist_and_not_empty(const char *fname);

/* database functions */
int create_DB(mainnode_t *DB_head[], filenames_t *file_head);
int scan_createDB(mainnode_t *DB_head[], const char *fname);

/* helper functions */
mainnode_t *create_word_node(const char *word);
subnode_t *create_subnode(const char *fname);

mainnode_t *find_wordnode(mainnode_t *head, const char *word);
subnode_t *find_subnode(subnode_t *head, const char *fname);

/* display */
void display_DB(mainnode_t *DB_head[]);

/* search */
void search_DB(mainnode_t *DB_head[], const char *query);

/* update */
int update_DB(mainnode_t *DB_head[], const char *newfile);

/* save */
int save_DB_to_file(mainnode_t *DB_head[], const char *out_filename);

/* free memory */
void free_database(mainnode_t *DB_head[]);

#endif