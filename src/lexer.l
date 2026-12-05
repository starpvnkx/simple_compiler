%{
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"
%}

%option noyywrap
%option nounput
%option noinput

%%
ARRAY                 { return ARRAY; }
IF                    { return IF; }
IFELSE                { return IFELSE; }
SET                   { return SET; }
THEN                  { return THEN; }
ELSE                  { return ELSE; }
PRINTNL               { return PRINTNL; }
PRINT                 { return PRINT; }
REPEATN               { return REPEATN; }
REPEATIF              { return REPEATIF; }
[+]                   { return PLUS; }
[-]                   { return MINUS; }
[*]                   { return TIMES; }
[%]                   { return MODULE; }
[/]                   { return DIVIDE; }
[<]                   { return LESS; }
[>]                   { return GREATER; }
[=]                   { return EQUAL; }
[{]                   { return LBRACE; }
[}]                   { return RBRACE; }
[\[]                  { return LBRACKET; }
[\]]                  { return RBRACKET; }
[;]                   { return SEMI; }
[oO][rR]              { return OR; }
[aA][nN][dD]          { return AND; }
[nN][oO][tT]          { return NOT; }
["][^"\n]*["]         { yylval.str = strdup(yytext); return STRING; }
[a-zA-Z][a-zA-Z0-9_]* { yylval.str = strdup(yytext); return VNAME; }
[0-9]+                { yylval.numb = atoi(yytext); return NUMBER; }
[ \t\r\n]+            {}
.                     {}
%%
