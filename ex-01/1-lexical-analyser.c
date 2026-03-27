#include <stdio.h>
#include <ctype.h>
#include <string.h>

void keyword(char str[]) {
    char keywords[7][10] = {"int","float","char","while","do","for","if"};
    int i, flag = 0;

    for(i = 0; i < 7; i++) {
        if(strcmp(keywords[i], str) == 0) {
            flag = 1;
            break;
        }
    }

    if(flag)
        printf("\n%s is a keyword", str);
    else
        printf("\n%s is an identifier", str);
}

int main() {
    FILE *f1, *f2, *f3, *f4;
    char c, str[20];
    int num[100], tokenvalue = 0;
    int i = 0, j = 0, k = 0;

    printf("Enter the C program (Press Ctrl+D to stop):\n");

    f1 = fopen("input.txt", "w");
    while((c = getchar()) != EOF)
        putc(c, f1);
    fclose(f1);

    f1 = fopen("input.txt", "r");
    f2 = fopen("identifier.txt", "w");
    f3 = fopen("specialchar.txt", "w");
    f4 = fopen("operators.txt", "w");

    while((c = getc(f1)) != EOF) {
        // Numbers
        if(isdigit(c)) {
            tokenvalue = c - '0';
            c = getc(f1);

            while(isdigit(c)) {
                tokenvalue = tokenvalue * 10 + (c - '0');
                c = getc(f1);
            }

            num[i++] = tokenvalue;
            ungetc(c, f1);
        }
        // Identifiers / Keywords
        else if(isalpha(c)) {
            putc(c, f2);
            c = getc(f1);

            while(isalnum(c) || c == '_' || c == '$') {
                putc(c, f2);
                c = getc(f1);
            }

            putc(' ', f2);
            ungetc(c, f1);
        }
        // Operators
        else if(c=='+' || c=='-' || c=='*' || c=='<' || c=='>' || c=='/' || c=='&' || c=='%' || c=='^' || c=='=') {
            putc(c, f4);
        }
        // Special Characters
        else {
            putc(c, f3);
        }
    }

    fclose(f1);
    fclose(f2);
    fclose(f3);
    fclose(f4);

    // Print constants
    printf("\nConstants are: ");
    for(j = 0; j < i; j++)
        printf("%d ", num[j]);

    // Identify keywords & identifiers
    f2 = fopen("identifier.txt", "r");
    printf("\nKeywords and Identifiers:");

    while((c = getc(f2)) != EOF) {
        if(c != ' ')
            str[k++] = c;
        else {
            str[k] = '\0';
            keyword(str);
            k = 0;
        }
    }

    fclose(f2);

    // Print special characters
    f3 = fopen("specialchar.txt", "r");
    printf("\nSpecial characters: ");
    while((c = getc(f3)) != EOF)
        printf("%c ", c);
    fclose(f3);

    // Print operators
    f4 = fopen("operators.txt", "r");
    printf("\nOperators: ");
    while((c = getc(f4)) != EOF)
        printf("%c ", c);
    fclose(f4);

    return 0;
}
