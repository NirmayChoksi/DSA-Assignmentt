#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STR_MAX_LEN 255
#define PHONE_LEN 11
#define TABLE_SIZE 10
#define USER_FILE "phonebook.txt"

typedef struct Contact
{
    char firstName[STR_MAX_LEN];
    char lastName[STR_MAX_LEN];
    char phoneNumber[PHONE_LEN];
    struct Contact *left;
    struct Contact *right;
} Contact;

typedef struct User
{
    char phoneNumber[PHONE_LEN];
    char password[STR_MAX_LEN];
    Contact *contacts;
    struct User *next;
} User;

User *hashTable[TABLE_SIZE];

// Hash Table Functions

void InitializeHashTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
        hashTable[i] = NULL;
}

unsigned int Hash(char *phoneNumber)
{
    int len = strnlen(phoneNumber, PHONE_LEN);
    unsigned int hashValue = 0;
    for (int i = 0; i < len; i++)
    {
        hashValue += phoneNumber[i];
        hashValue = (hashValue * phoneNumber[i]) % TABLE_SIZE;
    }
    return hashValue;
}

int HashTableInsert(User *user)
{
    if (user == NULL)
        return 0;
    int index = Hash(user->phoneNumber);
    user->next = hashTable[index];
    hashTable[index] = user;
    return 1;
}

User *HashTableLookup(char *phoneNumber)
{
    int index = Hash(phoneNumber);
    User *tmp = hashTable[index];
    while (tmp != NULL && strncmp(tmp->phoneNumber, phoneNumber, PHONE_LEN) != 0)
        tmp = tmp->next;

    return tmp;
}

User *HashTableDelete(char *phoneNumber)
{
    int index = Hash(phoneNumber);
    User *tmp = hashTable[index];
    User *prev = NULL;
    while (tmp != NULL && strncmp(tmp->phoneNumber, phoneNumber, PHONE_LEN) != 0)
    {
        prev = tmp;
        tmp = tmp->next;
    }
    if (tmp == NULL)
        return NULL;
    if (prev == NULL)
        hashTable[index] = tmp->next;
    else
        prev->next = tmp->next;
    return tmp;
}

void PrintTable()
{
    printf("Start\n");
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        if (hashTable[i] == NULL)
            printf("\t%i\t---\n", i);
        else
        {
            printf("\t%i\t", i);
            User *tmp = hashTable[i];
            while (tmp != NULL)
            {
                printf("%s - ", tmp->phoneNumber);
                tmp = tmp->next;
            }
            printf("\n");
        }
    }
    printf("End\n");
}

// Binary Search Tree Functions

Contact *BinarySearchTreeInsert(Contact *node, char firstName[STR_MAX_LEN], char lastName[STR_MAX_LEN], char phoneNumber[PHONE_LEN])
{
    if (node == NULL)
    {
        Contact *newNode = (Contact *)malloc(sizeof(Contact));
        strcpy(newNode->firstName, firstName);
        strcpy(newNode->lastName, lastName);
        strcpy(newNode->phoneNumber, phoneNumber);
        newNode->left = newNode->right = NULL;
        return newNode;
    }

    int cmp = strncmp(phoneNumber, node->phoneNumber, PHONE_LEN);

    if (cmp < 0)
        node->left = BinarySearchTreeInsert(node->left, firstName, lastName, phoneNumber);
    else if (cmp > 0)
        node->right = BinarySearchTreeInsert(node->right, firstName, lastName, phoneNumber);
    else
        printf("Contact with phone number %s already exists.\n", phoneNumber);

    return node;
}

Contact *FindSuccessor(Contact *node)
{
    Contact *current = node;
    while (current && current->left != NULL)
        current = current->left;
    return current;
}

Contact *BinarySearchTreeDelete(Contact *node, char phoneNumber[PHONE_LEN])
{
    if (node == NULL)
        return node;

    int cmp = strncmp(phoneNumber, node->phoneNumber, PHONE_LEN);

    if (cmp < 0)
        node->left = BinarySearchTreeDelete(node->left, phoneNumber);
    else if (cmp > 0)
        node->right = BinarySearchTreeDelete(node->right, phoneNumber);
    else
    {
        Contact *tmp = NULL;
        if (node->left == NULL)
        {
            tmp = node->right;
            free(node);
            return tmp;
        }
        else if (node->right == NULL)
        {
            tmp = node->left;
            free(node);
            return tmp;
        }

        tmp = FindSuccessor(node->right);
        strcpy(node->phoneNumber, tmp->phoneNumber);
        node->right = BinarySearchTreeDelete(node->right, tmp->phoneNumber);
    }
    return node;
}

Contact *BinarySearchTreeSearch(Contact *node, char phoneNumber[PHONE_LEN])
{
    if (node == NULL)
        return node;

    int cmp = strncmp(phoneNumber, node->phoneNumber, PHONE_LEN);
    if (cmp == 0)
        return node;
    else if (cmp < 0)
        return BinarySearchTreeSearch(node->left, phoneNumber);
    return BinarySearchTreeSearch(node->right, phoneNumber);
}

void InOrderTraversal(Contact *node)
{
    if (node == NULL)
        return;

    InOrderTraversal(node->left);
    printf("\t%s %s\t%s\n", node->firstName, node->lastName, node->phoneNumber);
    InOrderTraversal(node->right);
}

void FreeContacts(Contact *node)
{
    if (!node)
        return;
    FreeContacts(node->left);
    FreeContacts(node->right);
    free(node);
}

// File System

void LoadUsers()
{
    FILE *fp = fopen(USER_FILE, "r");
    if (!fp)
        return;
    char phoneNumber[PHONE_LEN], password[STR_MAX_LEN];
    while (fscanf(fp, "%s %s", phoneNumber, password) != EOF)
    {
        User *existingUser = HashTableLookup(phoneNumber);
        if (existingUser != NULL)
        {
            printf("User With This Phone Numer Exists!");
            return;
        }

        User *user = (User *)malloc(sizeof(User));
        if (user == NULL)
        {
            printf("Error Loading Users!\n");
            return;
        }

        strncpy(user->phoneNumber, phoneNumber, PHONE_LEN);
        strncpy(user->password, password, STR_MAX_LEN);
        user->contacts = NULL;
        user->next = NULL;

        int flag = HashTableInsert(user);
        if (flag)
        {
            printf("User Successfully Added!\n");
            continue;
        }

        printf("Error Adding User!\n");
        return;
    }
}

void SaveUsers()
{
    FILE *fp = fopen(USER_FILE, "w");
    if (!fp)
    {
        printf("Error saving users.\n");
        return;
    }

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        User *user = hashTable[i];
        while (user)
        {
            fprintf(fp, "%s %s\n", user->phoneNumber, user->password);
            user = user->next;
        }
    }

    fclose(fp);
}

void LoadUserContacts(User *user)
{
    char filename[100];
    sprintf(filename, "%s.txt", user->phoneNumber);
    FILE *fp = fopen(filename, "r");
    if (!fp)
        return;

    char firstName[STR_MAX_LEN], lastName[STR_MAX_LEN], phoneNumber[PHONE_LEN];
    while (fscanf(fp, "%s %s %s", firstName, lastName, phoneNumber) != EOF)
        user->contacts = BinarySearchTreeInsert(user->contacts, firstName, lastName, phoneNumber);

    fclose(fp);
}

void SaveContactsToFile(FILE *fp, Contact *node)
{
    if (node != NULL)
    {
        fprintf(fp, "%s %s %s\n", node->firstName, node->lastName, node->phoneNumber);
        SaveContactsToFile(fp, node->left);
        SaveContactsToFile(fp, node->right);
    }
}

void SaveUserContacts(User *user)
{
    char filename[100];
    sprintf(filename, "%s.txt", user->phoneNumber);
    FILE *fp = fopen(filename, "w");
    if (!fp)
        return;
    SaveContactsToFile(fp, user->contacts);
}

// Main Code

void Login()
{
    int choice;
    char phoneNumber[PHONE_LEN], password[STR_MAX_LEN], firstName[STR_MAX_LEN], lastName[STR_MAX_LEN];
    printf("Enter your phone number: ");
    scanf("%10s", phoneNumber);
    printf("Enter your password: ");
    scanf("%254s", password);

    User *user = HashTableLookup(phoneNumber);
    if (user == NULL)
    {
        printf("User not found!\n");
        return;
    }

    if (strncmp(user->password, password, STR_MAX_LEN) != 0)
    {
        printf("Invalid phone number or password!\n");
        return;
    }

    LoadUserContacts(user);

    while (1)
    {
        printf("1. Display Contacts\n2. Add Contact\n3. Delete Contact\n4. Search Contact\n5. Delete User\n6. Logout\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            InOrderTraversal(user->contacts);
            break;
        case 2:
            printf("Enter phone number: ");
            scanf("%10s", phoneNumber);
            printf("Enter first name: ");
            scanf("%254s", firstName);
            printf("Enter last name: ");
            scanf("%254s", lastName);
            user->contacts = BinarySearchTreeInsert(user->contacts, firstName, lastName, phoneNumber);
            break;
        case 3:
            printf("Enter phone number to delete: ");
            scanf("%10s", phoneNumber);
            user->contacts = BinarySearchTreeDelete(user->contacts, phoneNumber);
            break;
        case 4:
            printf("Enter phone number to search: ");
            scanf("%10s", phoneNumber);
            Contact *tmpContact = BinarySearchTreeSearch(user->contacts, phoneNumber);
            if (tmpContact == NULL)
            {
                printf("Contact Not Found!\n");
                break;
            }
            printf("\t%s %s\t%s\n", tmpContact->firstName, tmpContact->lastName, tmpContact->phoneNumber);
            break;
        case 5:
            User *tmpUser = HashTableDelete(user->phoneNumber);
            if (tmpUser == NULL)
            {
                printf("Error Deleting User!");
                break;
            }
            if (tmpUser->contacts)
                FreeContacts(tmpUser->contacts);
            free(tmpUser);
            return;
            break;
        case 6:
            printf("Logging Out!\n");
            SaveUserContacts(user);
            return;
            break;
        default:
            printf("Invalid Choice!\n");
            break;
        }
    }
}

void Register()
{
    char phoneNumber[PHONE_LEN], password[STR_MAX_LEN];

    printf("Enter your phone number: ");
    scanf("%10s", phoneNumber);

    User *existingUser = HashTableLookup(phoneNumber);
    if (existingUser != NULL)
    {
        printf("User With This Phone Numer Exists!");
        return;
    }

    printf("Enter your password: ");
    scanf("%254s", password);

    User *user = (User *)malloc(sizeof(User));
    if (user == NULL)
    {
        printf("Error Allocation Memory!\n");
        return;
    }

    strncpy(user->phoneNumber, phoneNumber, PHONE_LEN);
    strncpy(user->password, password, STR_MAX_LEN);
    user->contacts = NULL;
    user->next = NULL;

    int flag = HashTableInsert(user);
    if (flag)
    {
        printf("User Successfully Added!\n");
        return;
    }

    printf("Error Adding User!\n");
    return;
}

int main()
{
    InitializeHashTable();
    LoadUsers();
    int choice;

    while (1)
    {
        printf("===== PHONEBOOK SYSTEM =====\n");
        printf("1. Login\n2. Register\n3. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            Login();
            break;
        case 2:
            Register();
            break;
        case 3:
            printf("Exiting!\n");
            SaveUsers();
            return 1;
            break;
        default:
            printf("Invalid Choice!\n");
            break;
        }
    }
}
