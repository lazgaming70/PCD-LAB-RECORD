#include <stdio.h>
#include <string.h>

struct op {
    char l;
    char r[20];
} op[10], pr[10];

int main() {
    int i, j, n, z = 0;
    char *p, temp;

    printf("\nEnter the number of values: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\nLeft: ");
        scanf(" %c", &op[i].l);

        printf("Right: ");
        scanf("%s", op[i].r);
    }

    printf("\nIntermediate code\n");
    for (i = 0; i < n; i++)
        printf("%c = %s\n", op[i].l, op[i].r);

    // Dead code elimination
    for (i = 0; i < n; i++) {
        temp = op[i].l;
        p = NULL;

        for (j = 0; j < n; j++) {
            p = strchr(op[j].r, temp);
            if (p) {
                pr[z].l = op[i].l;
                strcpy(pr[z].r, op[i].r);
                z++;
                break;
            }
        }
    }

    printf("\nAfter dead code elimination\n");
    for (i = 0; i < z; i++)
        printf("%c = %s\n", pr[i].l, pr[i].r);

    // Common subexpression elimination (fixed)
    for (i = 0; i < z; i++) {
        for (j = i + 1; j < z; j++) {
            if (strcmp(pr[i].r, pr[j].r) == 0) {
                char tempStr[2];
                tempStr[0] = pr[i].l;
                tempStr[1] = '\0';
                strcpy(pr[j].r, tempStr);
            }
        }
    }

    printf("\nEliminate common expression\n");
    for (i = 0; i < z; i++)
        printf("%c = %s\n", pr[i].l, pr[i].r);

    printf("\nOptimized code\n");
    for (i = 0; i < z; i++)
        if (pr[i].l != '\0')
            printf("%c = %s\n", pr[i].l, pr[i].r);

    return 0;
}