#define _POSIX_C_SOURCE 200809L
#include "table.h"

struct symbol table[MAX_VAR];
int num_sym = 0;

struct array_symbol arrays[MAX_ARR];
int num_arr = 0;

int find_symbol(const char *sname) {
    for (int i = 0; i < num_sym; i++) {
        if (strcmp(table[i].name, sname) == 0) {
            return i;
        }
    }
    return -1;
}

void set_symbol(const char *sname, int svalue) {
    int pos = find_symbol(sname);
    if (pos < 0) {
        if (num_sym >= MAX_VAR) {
            fprintf(stderr, "Error: Variable limit (%d) exceeded\n", MAX_VAR);
            exit(1);
        }
        table[num_sym].name = strdup(sname);
        table[num_sym].value = svalue;
        num_sym++;
    } else {
        table[pos].value = svalue;
    }
}

void print_table(void) {
    for (int i = 0; i < num_sym; i++) {
        printf("%s = %d\n", table[i].name, table[i].value);
    }
}

int find_array(const char *aname) {
    for (int i = 0; i < num_arr; i++) {
        if (strcmp(arrays[i].name, aname) == 0) {
            return i;
        }
    }
    return -1;
}

void declare_array(const char *aname, int size) {
    if (size <= 0) {
        fprintf(stderr, "Error: Array '%s' size must be positive (got %d)\n", aname, size);
        exit(1);
    }
    if (find_array(aname) >= 0) {
        fprintf(stderr, "Error: Array '%s' is already declared\n", aname);
        exit(1);
    }
    if (num_arr >= MAX_ARR) {
        fprintf(stderr, "Error: Array limit (%d) exceeded\n", MAX_ARR);
        exit(1);
    }

    int *values = calloc((size_t)size, sizeof(int));
    if (!values) {
        fprintf(stderr, "Error: Memory allocation failed for array '%s'\n", aname);
        exit(1);
    }

    arrays[num_arr].name = strdup(aname);
    arrays[num_arr].size = size;
    arrays[num_arr].values = values;
    num_arr++;
}

static int validate_array_access(const char *aname, int index) {
    int pos = find_array(aname);
    if (pos < 0) {
        fprintf(stderr, "Error: Undeclared array '%s'\n", aname);
        exit(1);
    }
    if (index < 0) {
        fprintf(stderr, "Error: Negative index %d for array '%s'\n", index, aname);
        exit(1);
    }
    if (index >= arrays[pos].size) {
        fprintf(stderr, "Error: Index %d out of bounds for array '%s' (size %d)\n",
                index, aname, arrays[pos].size);
        exit(1);
    }
    return pos;
}

int get_array_element(const char *aname, int index) {
    int pos = validate_array_access(aname, index);
    return arrays[pos].values[index];
}

void set_array_element(const char *aname, int index, int value) {
    int pos = validate_array_access(aname, index);
    arrays[pos].values[index] = value;
}

void free_arrays(void) {
    for (int i = 0; i < num_arr; i++) {
        free(arrays[i].name);
        free(arrays[i].values);
    }
    num_arr = 0;
}
