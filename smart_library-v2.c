#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[50];
    char author[40];
    int year;
    int isIssued;
    char issuedTo[40];
    struct Book *next;
};

struct TreeNode {
    int id;
    struct Book *book;
    struct TreeNode *left;
    struct TreeNode *right;
};

struct Book *head = NULL;
struct TreeNode *root = NULL;
int totalBooks = 0;

struct TreeNode *insertBST(struct TreeNode *node, struct Book *b)
{
    if (node == NULL) {
        struct TreeNode *newNode = (struct TreeNode *)malloc(sizeof(struct TreeNode));
        newNode->id = b->id;
        newNode->book = b;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (b->id < node->id) {
        node->left = insertBST(node->left, b);
    } else if (b->id > node->id) {
        node->right = insertBST(node->right, b);
    }
    return node;
}

struct Book *searchBST(struct TreeNode *node, int id)
{
    while (node != NULL) {
        if (id == node->id) {
            return node->book;
        } else if (id < node->id) {
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return NULL;
}

void addBook(int id, const char *title, const char *author, int year)
{
    struct Book *newBook = (struct Book *)malloc(sizeof(struct Book));
    newBook->id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->year = year;
    newBook->isIssued = 0;
    strcpy(newBook->issuedTo, "-");
    newBook->next = NULL;

    if (head == NULL) {
        head = newBook;
    } else {
        struct Book *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newBook;
    }

    root = insertBST(root, newBook);
    totalBooks++;
}

void printBook(struct Book *b)
{
    printf("%-5d %-26s %-20s %-6d ", b->id, b->title, b->author, b->year);
    if (b->isIssued == 1) {
        printf("Issued to %s\n", b->issuedTo);
    } else {
        printf("Available\n");
    }
}

void printHeader(void)
{
    printf("\n%-5s %-26s %-20s %-6s %s\n", "ID", "TITLE", "AUTHOR", "YEAR", "STATUS");
    printf("------------------------------------------------------------------------\n");
}

void displayAllBooks(void)
{
    struct Book *temp = head;
    printf("\n===== ALL BOOKS =====");
    printHeader();
    while (temp != NULL) {
        printBook(temp);
        temp = temp->next;
    }
}

void searchById(void)
{
    int id;
    printf("\nEnter Book ID: ");
    scanf("%d", &id);

    struct Book *found = searchBST(root, id);
    if (found == NULL) {
        printf("Book with ID %d not found.\n", id);
    } else {
        printHeader();
        printBook(found);
    }
}

void searchByTitle(void)
{
    char keyword[50];
    int found = 0;
    struct Book *temp = head;

    printf("\nEnter title keyword: ");
    scanf(" %49[^\n]", keyword);

    while (temp != NULL) {
        if (strstr(temp->title, keyword) != NULL) {
            if (found == 0) {
                printHeader();
            }
            printBook(temp);
            found = 1;
        }
        temp = temp->next;
    }

    if (found == 0) {
        printf("No matching book found.\n");
    }
}

void sortBooks(void)
{
    struct Book *arr[10];
    struct Book *temp = head;
    int i, j, choice;

    for (i = 0; temp != NULL; i++) {
        arr[i] = temp;
        temp = temp->next;
    }

    printf("\nSort by:\n1. Title\n2. Year\n3. ID\nEnter choice: ");
    scanf("%d", &choice);

    for (i = 0; i < totalBooks - 1; i++) {
        for (j = 0; j < totalBooks - 1 - i; j++) {
            int swap = 0;
            if (choice == 1 && strcmp(arr[j]->title, arr[j + 1]->title) > 0) {
                swap = 1;
            } else if (choice == 2 && arr[j]->year > arr[j + 1]->year) {
                swap = 1;
            } else if (choice == 3 && arr[j]->id > arr[j + 1]->id) {
                swap = 1;
            }

            if (swap == 1) {
                struct Book *t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }

    printf("\n===== SORTED BOOKS =====");
    printHeader();
    for (i = 0; i < totalBooks; i++) {
        printBook(arr[i]);
    }
}

void issueBook(void)
{
    int id;
    printf("\nEnter Book ID to issue: ");
    scanf("%d", &id);

    struct Book *b = searchBST(root, id);
    if (b == NULL) {
        printf("Book not found.\n");
    } else if (b->isIssued == 1) {
        printf("Already issued to %s.\n", b->issuedTo);
    } else {
        printf("Enter student name: ");
        scanf(" %39[^\n]", b->issuedTo);
        b->isIssued = 1;
        printf("Book issued successfully!\n");
    }
}

void returnBook(void)
{
    int id;
    printf("\nEnter Book ID to return: ");
    scanf("%d", &id);

    struct Book *b = searchBST(root, id);
    if (b == NULL) {
        printf("Book not found.\n");
    } else if (b->isIssued == 0) {
        printf("This book is not issued.\n");
    } else {
        b->isIssued = 0;
        strcpy(b->issuedTo, "-");
        printf("Book returned successfully!\n");
    }
}

void loadBooks(void)
{
    addBook(102, "Wings of Fire",           "A.P.J. Abdul Kalam", 1999);
    addBook(101, "Data Structures Using C", "Reema Thareja",      2014);
    addBook(103, "Let Us C",                "Yashavant Kanetkar", 1998);
}

int main(void)
{
    int choice;
    loadBooks();

    do {
        printf("\n===== SMART LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Display All Books\n");
        printf("2. Search by ID (BST)\n");
        printf("3. Search by Title (Linear Search)\n");
        printf("4. Sort Books (Bubble Sort)\n");
        printf("5. Issue a Book\n");
        printf("6. Return a Book\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayAllBooks(); break;
            case 2: searchById();      break;
            case 3: searchByTitle();   break;
            case 4: sortBooks();       break;
            case 5: issueBook();       break;
            case 6: returnBook();      break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
