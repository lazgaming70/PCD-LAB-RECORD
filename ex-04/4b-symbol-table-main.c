#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define SIZE 100

struct symbol {
    char name[20];
    char datatype[20];
    char value[20];
    int line_no;
};
struct symbol table[SIZE];
int count = 0;
void insert(char name[], char datatype[], char value[], int line_no)
{
    for (int i = 0; i < count; i++)
    {
        if (strcmp(table[i].name, name) == 0)
        {
            printf("Duplicate variable ignored: %s\n", name);
            return;
        }
    }
    strcpy(table[count].name, name);
    strcpy(table[count].datatype, datatype);
    strcpy(table[count].value, value);
    table[count].line_no = line_no;
    count++;
}

void display()
{
    if (count == 0)
    {
        printf("Symbol Table is Empty!\n");
        return;
    }
    printf("\nSYMBOL TABLE\n");
    printf("-------------------------------------------------\n");
    printf("Name\tType\tValue\tLine No\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < count; i++)
    {
        printf("%s\t%s\t%s\t%d\n",
               table[i].name,
               table[i].datatype,
               table[i].value,
               table[i].line_no);
    }
}

int main()
{
    FILE *fp;
    char datatype[20], name[20], value[20];
    int line_no = 1;
    printf("\nSHOBAN CHIDDARTH - 727723EUIT223\n");
    fp = fopen("4b-input.txt", "r");
    if (fp == NULL)
    {
        printf("Error: Could not open input file.\n");
        return 1;
}

while (fscanf(fp, "%s %s %s", datatype, name, value) != EOF)
    {
        insert(name, datatype, value, line_no);
        line_no++;
    }
    fclose(fp);
    display();
    return 0;
}
