#ifndef TYPES_H
#define TYPES_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define e_SUCCESS 0
#define e_FAILURE 1

typedef enum{
    e_view,
    e_edit,
    e_help,
    e_unsupport,
}opretion_type;

typedef struct mp3tag{
    char tag[5];
    FILE *S_fp;
    FILE *D_fp;
    char new_content[100];
}mp3_t;

/* Common */
int conversion(int num, int size);

/* View */
opretion_type check_opretion(char *argv[]);
int read_validation_mp3tag(int argc , char *argv[],mp3_t *ptr);

/* Edit */
int check_validation_edit(int argc , char *argv[],mp3_t *ptr);
int do_edit(int argc , char *argv[], mp3_t *ptr);

#endif