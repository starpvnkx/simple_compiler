#ifndef TABLE_H
#define TABLE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_VAR 30
#define MAX_ARR 30

struct symbol {
    char *name;
    int value;
};

struct array_symbol {
    char *name;
    int size;
    int *values;
};

extern struct symbol table[MAX_VAR];
extern int num_sym;

extern struct array_symbol arrays[MAX_ARR];
extern int num_arr;

/* Scalar variable operations */
int find_symbol(const char *sname);
void set_symbol(const char *sname, int svalue);
void print_table(void);

/* Integer array storage operations */
int find_array(const char *aname);
void declare_array(const char *aname, int size);
int get_array_element(const char *aname, int index);
void set_array_element(const char *aname, int index, int value);
void free_arrays(void);

#endif
