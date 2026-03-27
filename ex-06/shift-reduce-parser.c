#include <stdio.h>
#include <string.h>

struct stack {
    char s[20];
    int top;
};

struct stack st;

/* -------- stack functions */
int isempty() {
    return (st.top == 0);
}

void push(char p) {
    st.s[st.top++] = p;
}

char pop() {
    if (!isempty())
        return st.s[--st.top];
    return '\0';
}

void disp() {
    for (int i = 0; i < st.top; i++)
        printf("%c", st.s[i]);
}

/* reduce */
int reduce(int *j, char rp[10][10], int n, char lp[10]) {
    int i, k;
    char u[20];

    for (i = 0; i < st.top; i++) {
        int len = st.top - i;
        strncpy(u, &st.s[i], len);
        u[len] = '\0';

        for (k = 0; k < n; k++) {
            if (strcmp(rp[k], u) == 0) {
                st.top = i;
                push(lp[k]);
                return k;
            }
        }
    }
    return 99;
}

/* shift */
int shift(char ip[], int *j) {
    push(ip[*j]);
    (*j)++;
    return 1;
}

/* main */
void main() {
    int n, i, j = 0, k, h;
    char lp[10];
    char ip[20];
    char rp[10][10];

    st.top = 0;

    printf("Enter the number of productions: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter left side: ");
        scanf(" %c", &lp[i]);

        printf("Enter right side: ");
        scanf("%s", rp[i]);
    }

    printf("Enter input string: ");
    scanf("%s", ip);

    strcat(ip, "$");
    push('$');

    printf("\nSTACK\tINPUT\tACTION\n");
    printf("\t\n");

    while (1) {
        disp();
        printf("\t%s\t", &ip[j]);

        if ((h = reduce(&j, rp, n, lp)) != 99) {
            printf("Reduce %c->%s\n", lp[h], rp[h]);
        }
        else if (ip[j] != '\0') {
            printf("Shift %c\n", ip[j]);
            shift(ip, &j);
        }

        if (st.top == 2 && st.s[0] == '$' && st.s[1] == lp[0] && ip[j] == '$') {
            disp();
            printf("\t\t%s\taccept\n", &ip[j]);
            break;
        }
    }
}