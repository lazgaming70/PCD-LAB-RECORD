%{
#include <stdio.h>
#include <stdlib.h>

int flag = 0;
int yylex();
int yyerror();
%}

%token NUMBER
%left '+' '-'
%left '*' '/' '%'

%%
ArithmeticExpression: E {
    printf("\nResult = %d\n", $$);
    return 0;
}
;

E:
    E '+' E { $$ = $1 + $3; }
  | E '-' E { $$ = $1 - $3; }
  | E '*' E { $$ = $1 * $3; }
  | E '/' E { $$ = $1 / $3; }
  | E '%' E { $$ = $1 % $3; }
  | '(' E ')' { $$ = $2; }
  | NUMBER { $$ = $1; }
;

%%

int main()
{
    printf("Enter Arithmetic Expression:\n");
    yyparse();

    if(flag == 0)
        printf("Valid Expression\n");

    return 0;
}

int yyerror()
{
    printf("Invalid Expression\n");
    flag = 1;
    return 0;
}