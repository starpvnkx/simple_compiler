#ifndef STMT_H
#define STMT_H

#include <stdio.h>
#include <stdlib.h>

typedef enum {
    STMT_SET,
    STMT_EXPR,
    STMT_IF,
    STMT_IFELSE,
    STMT_REPEATN,
    STMT_REPEATIF,
    STMT_PRINT,
    STMT_PRINTNL,
    STMT_BLOCK,
    STMT_ARRAY_DECL,
    STMT_ARRAY_SET
} stmt_t;

struct stmt {
    stmt_t kind;
    struct expr *var;
    struct expr *index;
    struct expr *val;
    struct stmt *s_if;
    struct stmt *s_else;
    struct stmt *s_body;
    struct stmt *next;
};

struct stmt *stmt_create(
    stmt_t kind,
    struct expr *var,
    struct expr *val,
    struct stmt *s_if,
    struct stmt *s_else,
    struct stmt *s_body,
    struct stmt *next
);

struct stmt *stmt_create_array_set(
    struct expr *var,
    struct expr *index,
    struct expr *val
);

int execute_stmt(struct stmt *s);

#endif
