/*
 * ============================================================
 *  SMART LIBRARY MANAGEMENT SYSTEM  (Console based, C language)
 * ============================================================
 *  Student  : Piyush Bansal
 *  Subject  : DSA Lab Project
 *
 *  DSA CONCEPTS USED (and where to find them in this file)
 *  -------------------------------------------------------
 *  1. LINKED LIST : All books are stored in a singly linked list.
 *                   (add at end, display, delete)       -> Part 3
 *  2. BST         : A Binary Search Tree is built on Book IDs so we
 *                   can find a book quickly.
 *                   (insert, search, inorder, delete)   -> Part 4
 *  3. SEARCHING   : a) Search by ID    -> uses the BST   (fast)
 *                   b) Search by title/author -> linear search
 *                      through the linked list           -> Part 5
 *  4. SORTING     : Bubble Sort is used to show books sorted by
 *                   title / author / year / id.          -> Part 6
 *
 *  HOW THE TWO STRUCTURES WORK TOGETHER
 *  ------------------------------------
 *  - The linked list OWNS the books (the real data lives here).
 *  - The BST only stores the ID and a POINTER to the book in the
 *    linked list. So searching by ID = walk the tree, then jump
 *    straight to the book.
 *
 *  HOW TO COMPILE AND RUN (in the VS Code terminal)
 *  ------------------------------------------------
 *      gcc smart_library.c -o smart_library
 *      ./smart_library          (on Windows:  smart_library.exe)
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>   /* malloc, free, exit */
#include <string.h>   /* strlen, strcpy, strcspn */
#include <ctype.h>    /* tolower */

#define TITLE_LEN   60
#define AUTHOR_LEN  40
#define NAME_LEN    40


/* ============================================================
 *  PART 1 : DATA STRUCTURES
 * ============================================================ */

/* One node of the LINKED LIST = one book */
struct Book {
    int  id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int  year;
    int  isIssued;              /* 0 = available, 1 = issued */
    char issuedTo[NAME_LEN];    /* name of the member who took it */
    struct Book *next;          /* pointer to the next book */
};

/* One node of the BINARY SEARCH TREE (searched by book id) */
struct TreeNode {
    int  id;
    struct Book *book;          /* points to the book in the linked list */
    struct TreeNode *left;      /* smaller ids go left  */
    struct TreeNode *right;     /* bigger  ids go right */
};

/* Global variables: the start of the list and the root of the tree */
struct Book     *head = NULL;
struct TreeNode *root = NULL;
int totalBooks = 0;


/* ============================================================
 *  PART 2 : SMALL HELPER FUNCTIONS (input and text handling)
 * ============================================================ */

/* Read a line of text safely (fgets is safer than scanf for strings) */
void readString(const char *prompt, char *dest, int size)
{
    size_t len;
    int c;

    printf("%s", prompt);
    if (fgets(dest, size, stdin) == NULL) {
        printf("\nInput ended. Goodbye!\n");
        exit(0);
    }

    len = strlen(dest);
    if (len > 0 && dest[len - 1] == '\n') {
        dest[len - 1] = '\0';                 /* remove the Enter key */
    } else {
        while ((c = getchar()) != '\n' && c != EOF) { }   /* throw away extra text */
    }
}

/* Read a whole number safely. Keeps asking until the user types a number. */
int readInt(const char *prompt)
{
    char line[50];
    int value;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nInput ended. Goodbye!\n");
            exit(0);
        }
        if (sscanf(line, "%d", &value) == 1) {
            return value;
        }
        printf("Invalid input! Please enter a number.\n");
    }
}

/* Wait for the user so the output stays on screen */
void waitForEnter(void)
{
    char dummy[10];
    printf("\nPress Enter to continue...");
    if (fgets(dummy, sizeof(dummy), stdin) == NULL) {
        exit(0);
    }
}

/* Copy text and convert it to lower case ("Java" -> "java") */
void toLowerCase(const char *source, char *dest)
{
    int i;
    for (i = 0; source[i] != '\0'; i++) {
        dest[i] = (char)tolower((unsigned char)source[i]);
    }
    dest[i] = '\0';
}

/* Returns 1 if 'keyword' is found inside 'text' (ignoring capital letters) */
int containsIgnoreCase(const char *text, const char *keyword)
{
    char lowerText[TITLE_LEN];
    char lowerKeyword[TITLE_LEN];

    toLowerCase(text, lowerText);
    toLowerCase(keyword, lowerKeyword);

    if (strstr(lowerText, lowerKeyword) != NULL) {
        return 1;
    }
    return 0;
}

/* Compare two strings ignoring capital letters (used in sorting).
 * Returns  <0 if a comes first,  0 if equal,  >0 if b comes first */
int compareIgnoreCase(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        int ca = tolower((unsigned char)a[i]);
        int cb = tolower((unsigned char)b[i]);
        if (ca != cb) {
            return ca - cb;
        }
        i++;
    }
    return tolower((unsigned char)a[i]) - tolower((unsigned char)b[i]);
}

/* Print the heading of the book table */
void printTableHeader(void)
{
    printf("\n%-6s %-30s %-20s %-6s %s\n", "ID", "TITLE", "AUTHOR", "YEAR", "STATUS");
    printf("-----------------------------------------------------------------------------------\n");
}

/* Print one book as one row of the table */
void printBookRow(struct Book *b)
{
    printf("%-6d %-30.30s %-20.20s %-6d ", b->id, b->title, b->author, b->year);
    if (b->isIssued) {
        printf("Issued to %s\n", b->issuedTo);
    } else {
        printf("Available\n");
    }
}


/* ============================================================
 *  PART 3 : LINKED LIST OPERATIONS
 * ============================================================ */

/* Create a new book node in memory (malloc) */
struct Book *createBook(int id, const char *title, const char *author, int year)
{
    struct Book *newBook = (struct Book *)malloc(sizeof(struct Book));
    if (newBook == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newBook->id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->year = year;
    newBook->isIssued = 0;
    newBook->issuedTo[0] = '\0';
    newBook->next = NULL;
    return newBook;
}

/* Add a book at the END of the linked list */
void addBookToList(struct Book *newBook)
{
    struct Book *temp;

    if (head == NULL) {            /* list is empty: new book becomes the head */
        head = newBook;
        return;
    }

    temp = head;
    while (temp->next != NULL) {   /* walk until the last node */
        temp = temp->next;
    }
    temp->next = newBook;          /* attach the new book after the last node */
}

/* Delete the book with the given id from the linked list */
void deleteBookFromList(int id)
{
    struct Book *current = head;
    struct Book *previous = NULL;

    /* find the book, remembering the one before it */
    while (current != NULL && current->id != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {         /* not found */
        return;
    }

    if (previous == NULL) {        /* deleting the first book */
        head = current->next;
    } else {                       /* skip over the book we are deleting */
        previous->next = current->next;
    }

    free(current);                 /* give the memory back */
    totalBooks--;
}

/* Display all books by walking through the linked list from head to end */
void displayAllBooks(void)
{
    struct Book *temp = head;

    if (head == NULL) {
        printf("\nNo books in the library yet.\n");
        return;
    }

    printf("\n===== ALL BOOKS (Linked List order) =====");
    printTableHeader();
    while (temp != NULL) {
        printBookRow(temp);
        temp = temp->next;         /* move to the next book */
    }
    printf("\nTotal books: %d\n", totalBooks);
}


/* ============================================================
 *  PART 4 : BINARY SEARCH TREE (BST) OPERATIONS
 *  Rule: left child id < parent id < right child id
 * ============================================================ */

/* Insert a book into the BST. Returns the (possibly new) root of this subtree. */
struct TreeNode *insertBST(struct TreeNode *node, struct Book *book)
{
    if (node == NULL) {            /* found an empty place: create the node here */
        struct TreeNode *newNode = (struct TreeNode *)malloc(sizeof(struct TreeNode));
        if (newNode == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
        newNode->id = book->id;
        newNode->book = book;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (book->id < node->id) {
        node->left = insertBST(node->left, book);     /* go left  */
    } else if (book->id > node->id) {
        node->right = insertBST(node->right, book);   /* go right */
    }
    return node;
}

/* SEARCH in the BST. Returns the book, or NULL if the id does not exist.
 * Each step throws away half of the tree, so it is fast. */
struct Book *searchBST(struct TreeNode *node, int id)
{
    while (node != NULL) {
        if (id == node->id) {
            return node->book;     /* found! */
        } else if (id < node->id) {
            node = node->left;     /* smaller: look in the left side */
        } else {
            node = node->right;    /* bigger: look in the right side */
        }
    }
    return NULL;                   /* reached the end: not found */
}

/* INORDER traversal (Left -> Node -> Right) gives IDs in sorted order */
void inorderBST(struct TreeNode *node)
{
    if (node == NULL) {
        return;
    }
    inorderBST(node->left);        /* 1. visit left subtree  */
    printBookRow(node->book);      /* 2. visit this node     */
    inorderBST(node->right);       /* 3. visit right subtree */
}

/* Find the smallest id in a subtree (keep going left) */
struct TreeNode *findMin(struct TreeNode *node)
{
    while (node->left != NULL) {
        node = node->left;
    }
    return node;
}

/* Delete a node from the BST. There are 3 cases (see comments below).
 * NOTE: this only removes the tree node; the book itself is freed
 * later by deleteBookFromList(). */
struct TreeNode *deleteBST(struct TreeNode *node, int id)
{
    struct TreeNode *temp;

    if (node == NULL) {
        return NULL;
    }

    if (id < node->id) {
        node->left = deleteBST(node->left, id);
    } else if (id > node->id) {
        node->right = deleteBST(node->right, id);
    } else {
        /* We reached the node to delete */

        /* Case 1: no left child (also covers "no children") */
        if (node->left == NULL) {
            temp = node->right;
            free(node);
            return temp;
        }
        /* Case 2: no right child */
        if (node->right == NULL) {
            temp = node->left;
            free(node);
            return temp;
        }
        /* Case 3: two children.
         * Replace this node with its inorder successor (smallest node
         * on the right side), then delete that successor. */
        temp = findMin(node->right);
        node->id = temp->id;
        node->book = temp->book;
        node->right = deleteBST(node->right, temp->id);
    }
    return node;
}

/* Free every tree node (used when the program exits) */
void freeTree(struct TreeNode *node)
{
    if (node == NULL) {
        return;
    }
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

/* Free every book in the linked list (used when the program exits) */
void freeList(void)
{
    struct Book *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}


/* ============================================================
 *  PART 5 : LIBRARY FEATURES THAT USE LIST + BST + SEARCHING
 * ============================================================ */

/* Add a book to BOTH the linked list and the BST */
void addBook(int id, const char *title, const char *author, int year)
{
    struct Book *newBook = createBook(id, title, author, year);
    addBookToList(newBook);            /* store in the linked list */
    root = insertBST(root, newBook);   /* index it in the BST      */
    totalBooks++;
}

/* Menu option 1: ask the user for details and add the book */
void addNewBook(void)
{
    int id, year;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];

    printf("\n--- Add New Book ---\n");
    id = readInt("Enter Book ID (positive number): ");
    if (id <= 0) {
        printf("Book ID must be a positive number.\n");
        return;
    }
    if (searchBST(root, id) != NULL) {   /* BST search to avoid duplicate ids */
        printf("A book with ID %d already exists!\n", id);
        return;
    }

    readString("Enter Title : ", title, TITLE_LEN);
    readString("Enter Author: ", author, AUTHOR_LEN);
    if (strlen(title) == 0 || strlen(author) == 0) {
        printf("Title and author cannot be empty.\n");
        return;
    }
    year = readInt("Enter Publication Year: ");
    if (year < 1000 || year > 2100) {
        printf("Please enter a valid year (1000 - 2100).\n");
        return;
    }

    addBook(id, title, author, year);
    printf("Book added successfully!\n");
}

/* Menu option 3: SEARCH BY ID using the BST */
void searchById(void)
{
    int id;
    struct Book *found;

    id = readInt("\nEnter Book ID to search: ");
    found = searchBST(root, id);

    if (found == NULL) {
        printf("No book found with ID %d.\n", id);
    } else {
        printf("\nBook found!");
        printTableHeader();
        printBookRow(found);
    }
}

/* Menu option 4: LINEAR SEARCH by title or author in the linked list.
 * We check every book one by one. */
void searchByTitleOrAuthor(void)
{
    int choice, matches = 0;
    char keyword[TITLE_LEN];
    struct Book *temp = head;

    printf("\n1. Search by Title\n2. Search by Author\n");
    choice = readInt("Enter choice: ");
    if (choice != 1 && choice != 2) {
        printf("Invalid choice.\n");
        return;
    }

    readString("Enter word to search: ", keyword, TITLE_LEN);
    if (strlen(keyword) == 0) {
        printf("Search word cannot be empty.\n");
        return;
    }

    while (temp != NULL) {
        int isMatch;
        if (choice == 1) {
            isMatch = containsIgnoreCase(temp->title, keyword);
        } else {
            isMatch = containsIgnoreCase(temp->author, keyword);
        }

        if (isMatch) {
            if (matches == 0) {
                printf("\nMatching books:");
                printTableHeader();
            }
            printBookRow(temp);
            matches++;
        }
        temp = temp->next;
    }

    if (matches == 0) {
        printf("No matching books found.\n");
    } else {
        printf("\n%d book(s) found.\n", matches);
    }
}

/* Menu option 5: show books sorted by ID using BST inorder traversal */
void displaySortedById(void)
{
    if (root == NULL) {
        printf("\nNo books in the library yet.\n");
        return;
    }
    printf("\n===== BOOKS SORTED BY ID (BST Inorder Traversal) =====");
    printTableHeader();
    inorderBST(root);
}

/* Menu option 7: issue a book to a member */
void issueBook(void)
{
    int id;
    char name[NAME_LEN];
    struct Book *book;

    id = readInt("\nEnter Book ID to issue: ");
    book = searchBST(root, id);

    if (book == NULL) {
        printf("No book found with ID %d.\n", id);
    } else if (book->isIssued) {
        printf("Sorry, this book is already issued to %s.\n", book->issuedTo);
    } else {
        readString("Enter member name: ", name, NAME_LEN);
        if (strlen(name) == 0) {
            printf("Member name cannot be empty.\n");
            return;
        }
        book->isIssued = 1;
        strcpy(book->issuedTo, name);
        printf("\"%s\" has been issued to %s.\n", book->title, name);
    }
}

/* Menu option 8: return a book */
void returnBook(void)
{
    int id;
    struct Book *book;

    id = readInt("\nEnter Book ID to return: ");
    book = searchBST(root, id);

    if (book == NULL) {
        printf("No book found with ID %d.\n", id);
    } else if (!book->isIssued) {
        printf("This book is not issued, so it cannot be returned.\n");
    } else {
        printf("\"%s\" returned by %s. Thank you!\n", book->title, book->issuedTo);
        book->isIssued = 0;
        book->issuedTo[0] = '\0';
    }
}

/* Menu option 9: delete a book from the list AND from the BST */
void deleteBook(void)
{
    int id;
    struct Book *book;

    id = readInt("\nEnter Book ID to delete: ");
    book = searchBST(root, id);

    if (book == NULL) {
        printf("No book found with ID %d.\n", id);
        return;
    }
    if (book->isIssued) {
        printf("Cannot delete: this book is currently issued to %s.\n", book->issuedTo);
        return;
    }

    root = deleteBST(root, id);    /* 1. remove from the BST         */
    deleteBookFromList(id);        /* 2. remove from the linked list */
    printf("Book deleted successfully.\n");
}

/* Menu option 10: quick numbers about the library */
void showSummary(void)
{
    int issued = 0;
    struct Book *temp = head;

    while (temp != NULL) {
        if (temp->isIssued) {
            issued++;
        }
        temp = temp->next;
    }

    printf("\n===== LIBRARY SUMMARY =====\n");
    printf("Total books : %d\n", totalBooks);
    printf("Issued      : %d\n", issued);
    printf("Available   : %d\n", totalBooks - issued);
}


/* ============================================================
 *  PART 6 : SORTING (BUBBLE SORT)
 *  We do NOT change the linked list. We copy the book pointers into
 *  an array, sort the array, and print it. That keeps the BST safe.
 * ============================================================ */

/* Compare two books by the chosen field.
 * Returns a positive number if book 'a' should come AFTER book 'b'. */
int compareBooks(struct Book *a, struct Book *b, int field)
{
    if (field == 1) return compareIgnoreCase(a->title, b->title);
    if (field == 2) return compareIgnoreCase(a->author, b->author);
    if (field == 3) return a->year - b->year;
    return a->id - b->id;
}

/* Menu option 6: sort books and display them */
void sortAndDisplay(void)
{
    int field, i, j, swapped;
    struct Book **arr;             /* array of book pointers */
    struct Book *temp;
    struct Book *current = head;

    if (head == NULL) {
        printf("\nNo books in the library yet.\n");
        return;
    }

    printf("\nSort books by:\n1. Title\n2. Author\n3. Publication Year\n4. Book ID\n");
    field = readInt("Enter choice: ");
    if (field < 1 || field > 4) {
        printf("Invalid choice.\n");
        return;
    }

    /* Step 1: copy every book pointer from the linked list into an array */
    arr = (struct Book **)malloc(totalBooks * sizeof(struct Book *));
    if (arr == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    for (i = 0; current != NULL; i++) {
        arr[i] = current;
        current = current->next;
    }

    /* Step 2: BUBBLE SORT - compare neighbours and swap if out of order.
     * After each pass the biggest value "bubbles" to the end. */
    for (i = 0; i < totalBooks - 1; i++) {
        swapped = 0;
        for (j = 0; j < totalBooks - 1 - i; j++) {
            if (compareBooks(arr[j], arr[j + 1], field) > 0) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (swapped == 0) {        /* no swaps means already sorted: stop early */
            break;
        }
    }

    /* Step 3: print the sorted array */
    printf("\n===== SORTED BOOKS (Bubble Sort) =====");
    printTableHeader();
    for (i = 0; i < totalBooks; i++) {
        printBookRow(arr[i]);
    }

    free(arr);
}


/* ============================================================
 *  PART 7 : MENU AND MAIN
 * ============================================================ */

/* Put some books in the library at start so the demo is ready.
 * The IDs are in a mixed order on purpose, so the BST looks interesting. */
void loadSampleBooks(void)
{
    addBook(105, "The Alchemist",              "Paulo Coelho",      1988);
    addBook(102, "Wings of Fire",              "A.P.J. Abdul Kalam", 1999);
    addBook(108, "Let Us C",                   "Yashavant Kanetkar", 1998);
    addBook(101, "Data Structures Using C",    "Reema Thareja",     2014);
    addBook(104, "Introduction to Algorithms", "Thomas Cormen",     2009);
    addBook(110, "Clean Code",                 "Robert C. Martin",  2008);
}

void showMenu(void)
{
    printf("\n=========================================\n");
    printf("     SMART LIBRARY MANAGEMENT SYSTEM\n");
    printf("=========================================\n");
    printf(" 1. Add a new book\n");
    printf(" 2. Display all books\n");
    printf(" 3. Search book by ID          (BST)\n");
    printf(" 4. Search by title / author   (Linear Search)\n");
    printf(" 5. Display books sorted by ID (BST Inorder)\n");
    printf(" 6. Sort books                 (Bubble Sort)\n");
    printf(" 7. Issue a book\n");
    printf(" 8. Return a book\n");
    printf(" 9. Delete a book\n");
    printf("10. Library summary\n");
    printf(" 0. Exit\n");
    printf("-----------------------------------------\n");
}

int main(void)
{
    int choice;

    loadSampleBooks();

    do {
        showMenu();
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:  addNewBook();            break;
            case 2:  displayAllBooks();       break;
            case 3:  searchById();            break;
            case 4:  searchByTitleOrAuthor(); break;
            case 5:  displaySortedById();     break;
            case 6:  sortAndDisplay();        break;
            case 7:  issueBook();             break;
            case 8:  returnBook();            break;
            case 9:  deleteBook();            break;
            case 10: showSummary();           break;
            case 0:  printf("\nThank you for using the Library System. Goodbye!\n"); break;
            default: printf("\nInvalid choice! Please enter a number from 0 to 10.\n");
        }

        if (choice != 0) {
            waitForEnter();
        }
    } while (choice != 0);

    /* Release all memory before leaving */
    freeTree(root);
    freeList();
    return 0;
}
