# Smart Library Management System

**Student Name:** Piyush Bansal

**Subject:** Data Structures and Algorithms (DSA) Lab Project

**Language:** C

## Project Overview

The **Smart Library Management System** is a console-based C application that manages a collection of library books using core Data Structures and Algorithms. It allows users to view books, search by Book ID or Title, sort books by different fields, and issue or return books.

## DSA Concepts Used

1. **Singly Linked List (`struct Book`)**

   * Stores the actual book records dynamically using `malloc()`.

   * Supports traversal for displaying all books and linear searching by title.

2. **Binary Search Tree (`struct TreeNode`)**

   * Indexes books by their unique `Book ID` and holds a pointer to the corresponding node in the Linked List.

   * Enables fast lookup when searching, issuing, or returning a book.

   * Books are inserted in the order `102 → 101 → 103` so the tree remains balanced (`102` as root, `101` on the left, `103` on the right).

3. **Searching**

   * **BST Search:** Used to find a book by its `Book ID` in $O(\log n)$ average time.

   * **Linear Search:** Used to search books by a title keyword using `strstr()` in $O(n)$ time.

4. **Sorting**

   * **Bubble Sort:** Copies book pointers into a temporary array and sorts them by **Title**, **Publication Year**, or **Book ID** in $O(n^2)$ time without altering the Linked List or BST.

## Preloaded Books

The system comes preloaded with 3 books:

| Book ID | Title | Author | Year | 
| ----- | ----- | ----- | ----- | 
| 101 | Data Structures Using C | Reema Thareja | 2014 | 
| 102 | Wings of Fire | A.P.J. Abdul Kalam | 1999 | 
| 103 | Let Us C | Yashavant Kanetkar | 1998 | 

## Features (Menu Options)

1. **Display All Books** – Prints all books stored in the Linked List along with their availability status.

2. **Search by ID (BST)** – Searches for a book using the Binary Search Tree.

3. **Search by Title (Linear Search)** – Finds books whose title contains the entered keyword (case-sensitive).

4. **Sort Books (Bubble Sort)** – Displays books sorted by Title, Year, or ID.

5. **Issue a Book** – Marks an available book as issued and records the student's name.

6. **Return a Book** – Marks an issued book as available again.

7. **Exit** – Closes the program. 
