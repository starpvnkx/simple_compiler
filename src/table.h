#ifndef TABLE_H
#define TABLE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

/* One entry per name. Scalars and arrays share the table (one namespace):
   a name is either a scalar (is_array = 0, uses value) or an array
   (is_array = 1, uses size and values). */
struct symbol {
  char* name;
  int value;
  int is_array;
  int size;
  int *values;
};

#define MAX_VAR 30
#define MAX_ARRAY_SIZE 10000

extern struct symbol table[MAX_VAR];
extern int num_sym;

int find_symbol(char *sname);

void set_symbol(char *sname, int svalue);

/* Prints "Runtime error: MESSAGE" to stderr and exits with code 1. stdout is
   flushed first so earlier program output always comes before the error. */
void runtime_error(const char *fmt, ...)
  __attribute__((format(printf, 1, 2), noreturn));

/* Arrays. All errors print "Runtime error: ..." to stderr and exit(1). */
void declare_array(char *name, int size);
int  get_array_element(char *name, int index);
void set_array_element(char *name, int index, int value);

void print_table(void);

#endif
