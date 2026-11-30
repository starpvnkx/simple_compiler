#include "table.h"

struct symbol table[MAX_VAR];
int num_sym = 0;

void runtime_error(const char *fmt, ...) {
  va_list args;
  fflush(stdout);
  fprintf(stderr, "Runtime error: ");
  va_start(args, fmt);
  vfprintf(stderr, fmt, args);
  va_end(args);
  fprintf(stderr, "\n");
  exit(1);
}

int find_symbol(char *sname) {
  for (int i = 0; i < num_sym; i++)
    if (strcmp(table[i].name, sname) == 0)
      return i;
  return -1;
}

/* Reserves a new table slot for sname and returns its position. */
static int add_symbol(char *sname) {
  /* Check the limit before writing, so we never write past the table. */
  if (num_sym >= MAX_VAR)
    runtime_error("too many variables (max %d)", MAX_VAR);
  table[num_sym].name = sname;
  table[num_sym].value = 0;
  table[num_sym].is_array = 0;
  table[num_sym].size = 0;
  table[num_sym].values = NULL;
  return num_sym++;
}

void set_symbol(char *sname, int svalue) {
  int pos = find_symbol(sname);
  if (pos < 0) {
    pos = add_symbol(sname);
  } else if (table[pos].is_array) {
    runtime_error("'%s' is an array, use %s[index]", sname, sname);
  }
  table[pos].value = svalue;
}

void declare_array(char *name, int size) {
  int pos = find_symbol(name);
  if (pos >= 0) {
    if (table[pos].is_array)
      runtime_error("array '%s' is already declared", name);
    else
      runtime_error("'%s' is already a variable", name);
  }
  if (size < 1 || size > MAX_ARRAY_SIZE)
    runtime_error("invalid size %d for array '%s'", size, name);

  /* calloc zero-fills, so every element starts at 0. */
  int *values = calloc(size, sizeof(int));
  if (!values)
    runtime_error("out of memory for array '%s'", name);
  pos = add_symbol(name);
  table[pos].is_array = 1;
  table[pos].size = size;
  table[pos].values = values;
}

/* Shared checks for reads and writes, so both report identical messages.
   A scalar used with an index is reported like an undeclared array. */
static void check_array_access(int pos, char *name, int index) {
  if (pos < 0 || !table[pos].is_array)
    runtime_error("array '%s' has not been declared", name);
  if (index < 0)
    runtime_error("negative index %d for array '%s'", index, name);
  if (index >= table[pos].size)
    runtime_error("index %d out of bounds for array '%s' of size %d",
                  index, name, table[pos].size);
}

int get_array_element(char *name, int index) {
  int pos = find_symbol(name);
  check_array_access(pos, name, index);
  return table[pos].values[index];
}

void set_array_element(char *name, int index, int value) {
  int pos = find_symbol(name);
  check_array_access(pos, name, index);
  table[pos].values[index] = value;
}

void print_table(void) {
  for (int i = 0; i < num_sym; i++) {
    if (table[i].is_array) {
      printf("%s[%d] =", table[i].name, table[i].size);
      for (int j = 0; j < table[i].size; j++)
        printf(" %d", table[i].values[j]);
      printf("\n");
    } else {
      printf("%s = %d\n", table[i].name, table[i].value);
    }
  }
}
