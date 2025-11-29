#ifndef USER_AUTH_H
#define USER_AUTH_H

struct user {
    char username[50];
    char password[50];
    char name[50];
    int age;
    char gender[10];
};

extern char currentUser[50];

int registerUser();
int loginUser();

#endif
