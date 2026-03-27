#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define SIZE 100
struct symbol
{
    char name[20];
    char datatype[20];
    char value[20];
    int line_no;
};
struct symbol table[SIZE];
int count = 0;
int line_counter = 1; 
void insert()
{
    char name[20], datatype[20], value[20];
    printf("Enter Variable Name: ");
    scanf("%s", name);
    for(int i = 0; i < count; i++)
    {
        if(strcmp(table[i].name, name) == 0)
        {
            printf("Variable already exists!\n");
            return;
        }
    }
    printf("Enter Data Type: ");
    scanf("%s", datatype);
    printf("Enter Value (- if none): ");
    scanf("%s", value);
    strcpy(table[count].name, name);
    strcpy(table[count].datatype, datatype);
    strcpy(table[count].value, value);
    table[count].line_no = line_counter; 
    line_counter++;   
    count++;
    printf("Inserted Successfully!\n");
}   																		
										       	
void search()
{
    char name[20];
    int found = 0;
    printf("Enter Variable Name to Search: ");
    scanf("%s", name);
    for(int i = 0; i < count; i++)
    {
        if(strcmp(table[i].name, name) == 0)
        {
            printf("\nVariable Found!\n");
            printf("Name: %s\n", table[i].name);
            printf("Data Type: %s\n", table[i].datatype);
            printf("Value: %s\n", table[i].value);
            printf("Line Number: %d\n", table[i].line_no);
            found = 1;
            break;
        }
    }
    if(!found)
        printf("Variable Not Found!\n");
}

void display()
{
    if(count == 0)
    {
        printf("Symbol Table is Empty!\n");
        return;
    }
    printf("\nSYMBOL TABLE\n");
    printf("---------------------------------------------\n");
    printf("Name\tType\tValue\tLine No\n");
    printf("---------------------------------------------\n");
    for(int i = 0; i < count; i++)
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
    printf("\n SHOBAN CHIDDARTH - 727723EUIT223");
    int choice;
    while(1)
    {
        printf("\n1. Insert\n2. Search\n3. Display\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1: insert(); break;
            case 2: search(); break;
            case 3: display(); break;
            case 4: exit(0);
            default: printf("Invalid Choice!\n");
        }
    }

    return 0;
}
