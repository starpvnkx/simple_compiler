#ifndef TABLE_H
#define TABLE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_VAR 30

struct symbol {
    char *name;
    int value;
};

extern struct symbol table[MAX_VAR];
extern int num_sym;

int find_symbol(const char *sname);
void set_symbol(const char *sname, int svalue);
void print_table(void);

#endif
