#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "user_auth.h"

char currentUser[50] = "";

int registerUser() {
    struct user u;
    FILE *fp = fopen("users.txt", "a");
    if (!fp) return 0;

    printf("Enter username: ");
    scanf("%49s", u.username);
    printf("Enter password: ");
    scanf("%49s", u.password);
    printf("Enter name: ");
    scanf("%49s", u.name);
    printf("Enter age: ");
    scanf("%d", &u.age);

    int g;
    printf("Select gender:\n1. Male\n2. Female\n3. Others\nEnter choice: ");
    scanf("%d", &g);
    if (g == 1) strcpy(u.gender, "Male");
    else if (g == 2) strcpy(u.gender, "Female");
    else strcpy(u.gender, "Others");

    fprintf(fp, "%s %s %s %d %s\n", u.username, u.password, u.name, u.age, u.gender);
    fclose(fp);
    printf("Registration successful.\n");
    return 1;
}

int loginUser() {
    char username[50], password[50];
    struct user u;
    FILE *fp = fopen("users.txt", "r");
    if (!fp) return 0;

    printf("Enter username: ");
    scanf("%49s", username);
    printf("Enter password: ");
    scanf("%49s", password);

    while (fscanf(fp, "%49s %49s %49s %d %49s", u.username, u.password, u.name, &u.age, u.gender) != EOF) {
        if (strcmp(username, u.username) == 0 && strcmp(password, u.password) == 0) {
            strcpy(currentUser, u.username);
            printf("Login successful. Welcome %s!\n", u.name);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    printf("Invalid username or password.\n");
    return 0;
}
