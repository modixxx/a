%{
#include <stdio.h>
int count = 0;
%}
%%
"int"|"char"|"float"|"if"|"else" { printf("%s : Keyword\n", yytext); count++; }
[0-9]+ { printf("%s : Number\n", yytext); count++; }
'[a-zA-Z]' { printf("%s : Character\n", yytext); count++; }
[a-zA-Z_][a-zA-Z0-9_]* { printf("%s : Identifier\n", yytext); count++; }
\"[^\"]*\" { printf("%s : String\n", yytext); count++; }
[+\-*/=] { printf("%s : Operator\n", yytext); count++; }
[;(),{}] { printf("%s : Delimiter\n", yytext); count++; }
[ \t\n\032] ;
. { printf("%s : Unknown\n", yytext); count++; }
%%
int yywrap() {
    return 1;
}
int main() {
    printf("Enter input (Ctrl+Z then Enter to finish):\n");
    yylex();
    printf("\nTotal Tokens = %d\n", count);
    return 0;
}
/*
------------------------------------------------------------
LEX (LEXICAL ANALYZER GENERATOR) - THEORY
------------------------------------------------------------
Lex generates C code for a scanner based on regular expressions.
Structure:
1. Definitions: C headers and vars.
2. Rules: Pattern { Action }
3. User Code: main() and yywrap().

SAMPLE DEMO:
Input: int a = 10;
Output:
int : Keyword
a : Identifier
= : Operator
10 : Number
; : Delimiter
Total Tokens = 5
------------------------------------------------------------
*/