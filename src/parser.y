%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "table.h"
#include "expr.h"
#include "stmt.h"

extern FILE *yyin;
extern int yylex(void);
void yyerror(const char *s);

struct stmt *parser_result = 0;
%}

%token PLUS MINUS TIMES DIVIDE MODULE
       LESS GREATER EQUAL AND OR NOT
       LBRACE RBRACE LBRACKET RBRACKET SEMI
       ARRAY SET IF IFELSE THEN ELSE REPEATN REPEATIF PRINT PRINTNL

/********* Types of pseudovariables $$, $1,... **********/
%union {
    struct stmt *stmt;
    struct expr *expr;
    char *str;
    int numb;
};

%type <stmt> LS S
%type <expr> EXPR VARNAME
%token <numb> NUMBER
%token <str> STRING VNAME

/************* Precedence of operations ***************/
%left AND OR
%nonassoc LESS GREATER EQUAL
%left PLUS MINUS
%left TIMES DIVIDE MODULE
%right NOT UMINUS

%%
P: LS YYEOF { parser_result = $1; }

LS: S LS            { $$ = $1; $1->next = $2; }
  | /* epsilon */   { $$ = 0; }

S: ARRAY VARNAME LBRACKET NUMBER RBRACKET SEMI
       { $$ = stmt_create(STMT_ARRAY_DECL, $2, expr_create_int_value($4), 0, 0, 0, 0); }
 | SET VARNAME EXPR SEMI
       { $$ = stmt_create(STMT_SET, $2, $3, 0, 0, 0, 0); }
 | SET VARNAME LBRACKET EXPR RBRACKET EXPR SEMI
       { $$ = stmt_create_array_set($2, $4, $6); }
 | IFELSE EXPR THEN S S
       { $$ = stmt_create(STMT_IFELSE, 0, $2, $4, $5, 0, 0); }
 | IF EXPR THEN S
       { $$ = stmt_create(STMT_IF, 0, $2, $4, 0, 0, 0); }
 | REPEATN EXPR S
       { $$ = stmt_create(STMT_REPEATN, 0, $2, $3, 0, 0, 0); }
 | REPEATIF EXPR S
       { $$ = stmt_create(STMT_REPEATIF, 0, $2, $3, 0, 0, 0); }
 | PRINT EXPR SEMI
       { $$ = stmt_create(STMT_PRINT, $2, 0, 0, 0, 0, 0); }
 | PRINTNL EXPR SEMI
       { $$ = stmt_create(STMT_PRINTNL, $2, 0, 0, 0, 0, 0); }
 | LBRACE LS RBRACE
       { $$ = stmt_create(STMT_BLOCK, 0, 0, 0, 0, $2, 0); }

EXPR: EXPR PLUS EXPR      { $$ = expr_create(EXPR_ADD, $1, $3); }
    | EXPR MINUS EXPR     { $$ = expr_create(EXPR_SUB, $1, $3); }
    | EXPR TIMES EXPR     { $$ = expr_create(EXPR_MULTIPLY, $1, $3); }
    | EXPR DIVIDE EXPR    { $$ = expr_create(EXPR_DIV, $1, $3); }
    | EXPR MODULE EXPR    { $$ = expr_create(EXPR_MOD, $1, $3); }
    | EXPR LESS EXPR      { $$ = expr_create(EXPR_LESS, $1, $3); }
    | EXPR EQUAL EXPR     { $$ = expr_create(EXPR_EQUAL, $1, $3); }
    | EXPR GREATER EXPR   { $$ = expr_create(EXPR_GREATER, $1, $3); }
    | EXPR AND EXPR       { $$ = expr_create(EXPR_AND, $1, $3); }
    | EXPR OR EXPR        { $$ = expr_create(EXPR_OR, $1, $3); }
    | NOT EXPR                        { $$ = expr_create(EXPR_NOT, $2, 0); }
    | MINUS EXPR %prec UMINUS         { $$ = expr_create(EXPR_NEG, $2, 0); }
    | VNAME LBRACKET EXPR RBRACKET    { $$ = expr_create_array_access($1, $3); }
    | VARNAME                         { $$ = $1; }
    | NUMBER                          { $$ = expr_create_int_value($1); }
    | STRING                          { $$ = expr_create_str_value($1); }

VARNAME: VNAME { $$ = expr_create_vname($1); }
%%

int main(int argc, char *argv[]) {
    const char *filename = (argc > 1) ? argv[1] : "program.txt";
    yyin = fopen(filename, "r");
    if (!yyin) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        return 1;
    }

    int parse_status = yyparse();
    if (parse_status == 0) {
        execute_stmt(parser_result);
    }

    fclose(yyin);
    free_arrays();
    return parse_status == 0 ? 0 : 1;
}

void yyerror(const char *s) {
    fprintf(stderr, "Syntax error: %s\n", s);
}
