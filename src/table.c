#define _POSIX_C_SOURCE 200809L
#include "table.h"

struct symbol table[MAX_VAR];
int num_sym = 0;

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
