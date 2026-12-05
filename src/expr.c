#define _POSIX_C_SOURCE 200809L
#include "expr.h"
#include "table.h"

struct expr *expr_create(expr_t kind, struct expr *left, struct expr *right) {
    struct expr *e = malloc(sizeof(*e));
    if (!e) {
        fprintf(stderr, "Error: Memory allocation failed for expression\n");
        exit(1);
    }
    e->kind = kind;
    e->left = left;
    e->right = right;
    e->vname = NULL;
    e->ivalue = 0;
    e->strvalue = NULL;
    return e;
}

struct expr *expr_create_int_value(int value) {
    struct expr *e = expr_create(EXPR_NUMBER, 0, 0);
    e->ivalue = value;
    return e;
}

struct expr *expr_create_str_value(char *value) {
    struct expr *e = expr_create(EXPR_STR, 0, 0);
    e->strvalue = strdup(&value[1]);
    e->strvalue[strlen(value) - 2] = '\0';
    return e;
}

struct expr *expr_create_vname(char *value) {
    struct expr *e = expr_create(EXPR_VNAME, 0, 0);
    e->vname = strdup(value);
    return e;
}

struct expr *expr_create_array_access(char *name, struct expr *index) {
    struct expr *e = expr_create(EXPR_ARRAY_ACCESS, index, 0);
    e->vname = strdup(name);
    return e;
}

int expr_evaluate(struct expr *e) {
    if (!e) return 0;

    int l = expr_evaluate(e->left);
    int r = expr_evaluate(e->right);

    switch (e->kind) {
        case EXPR_ADD:      return l + r;
        case EXPR_SUB:      return l - r;
        case EXPR_MULTIPLY: return l * r;
        case EXPR_DIV:
            if (r != 0) {
                return l / r;
            } else {
                fprintf(stderr, "Error: Division by zero\n");
                exit(1);
            }
        case EXPR_MOD:
            if (r != 0) {
                return l % r;
            } else {
                fprintf(stderr, "Error: Division by zero\n");
                exit(1);
            }
        case EXPR_LESS:     return l < r;
        case EXPR_GREATER:  return l > r;
        case EXPR_EQUAL:    return l == r;
        case EXPR_AND:      return l && r;
        case EXPR_OR:       return l || r;
        case EXPR_NOT:      return !l;
        case EXPR_NEG:      return -l;
        case EXPR_NUMBER:   return e->ivalue;
        case EXPR_VNAME: {
            int index = find_symbol(e->vname);
            if (index >= 0) {
                return table[index].value;
            } else {
                fprintf(stderr, "Error: Unknown variable '%s'\n", e->vname);
                exit(1);
            }
        }
        case EXPR_ARRAY_ACCESS:
            return get_array_element(e->vname, l);
        case EXPR_STR:
            return 0;
    }
    return 0;
}

int print_expr(struct expr *e, int wnewline) {
    if (!e) return 0;

    if (e->kind == EXPR_NUMBER) {
        wnewline == 1 ? printf("%d\n", e->ivalue) : printf("%d", e->ivalue);
    } else if (e->kind == EXPR_STR) {
        wnewline == 1 ? printf("%s\n", e->strvalue) : printf("%s", e->strvalue);
    } else if (e->kind == EXPR_VNAME) {
        int value = expr_evaluate(e);
        wnewline == 1 ? printf("%d\n", value) : printf("%d", value);
    } else {
        int value = expr_evaluate(e);
        wnewline == 1 ? printf("%d\n", value) : printf("%d", value);
    }
    return 0;
}
