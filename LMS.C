#include <stdio.h>
#include <stdlib.h>

#define MAX_NAME    50
#define MAX_RECORDS 100
#define BOOK_FILE   "booklist.txt"
#define STUDENT_FILE "studentlist.txt"


struct book {
    int id;
    char name[MAX_NAME];
    char author[MAX_NAME];
    int price;
    int pages;
};

struct student {
    int id;
    char name[MAX_NAME];
    char course[MAX_NAME];
    int year;
};



void clearScreen(void) {
    system("cls");
}

void pauseScreen(void) {
    printf("\n Press Enter to continue...");
    getchar(); /* consume leftover newline */
    getchar(); /* wait for user press */
}

void flushInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void printSeparator(void) {
    printf(" ============================================================\n");
}

void printHeader(const char *title) {
    clearScreen();
    printSeparator();
    printf("  %s\n", title);
    printSeparator();
}


int loadBooks(struct book books[], int maxCount) {
    FILE *fp = fopen(BOOK_FILE, "r");
    int count = 0;
    if (fp == NULL) return 0;

    while (count < maxCount &&
           fscanf(fp, "%d|%49[^|]|%49[^|]|%d|%d\n",
                  &books[count].id,
                  books[count].name,
                  books[count].author,
                  &books[count].price,
                  &books[count].pages) == 5) {
        count++;
    }
    fclose(fp);
    return count;
}


void saveBooks(struct book books[], int count) {
    FILE *fp = fopen(BOOK_FILE, "w");
    int i;
    if (fp == NULL) {
        printf("\n ERROR: Could not open %s for writing!\n", BOOK_FILE);
        return;
    }
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%d|%d\n",
                books[i].id, books[i].name, books[i].author,
                books[i].price, books[i].pages);
    }
    fclose(fp);
}


void addBook(void) {
    struct book b;
    FILE *fp;

    printHeader("ADD BOOK");

    printf("\n Enter Book ID    : ");
    scanf("%d", &b.id);
    flushInput();

    printf(" Enter Book Name  : ");
    scanf(" %49[^\n]", b.name);
    flushInput();

    printf(" Enter Author     : ");
    scanf(" %49[^\n]", b.author);
    flushInput();

    printf(" Enter Price      : ");
    scanf("%d", &b.price);

    printf(" Enter Pages      : ");
    scanf("%d", &b.pages);

    fp = fopen(BOOK_FILE, "a");
    if (fp == NULL) {
        printf("\n ERROR: Could not open %s!\n", BOOK_FILE);
        pauseScreen();
        return;
    }

    fprintf(fp, "%d|%s|%s|%d|%d\n", b.id, b.name, b.author, b.price, b.pages);
    fclose(fp);

    printf("\n Book added successfully!\n");
    pauseScreen();
}


void viewBooks(void) {
    struct book books[MAX_RECORDS];
    int count, i;

    printHeader("VIEW ALL BOOKS");

    count = loadBooks(books, MAX_RECORDS);

    if (count == 0) {
        printf("\n No books found. The list is empty.\n");
        pauseScreen();
        return;
    }

    printf("\n %-5s | %-20s | %-20s | %-7s | %-5s\n", "ID", "Name", "Author", "Price", "Pages");
    printf(" ------+----------------------+----------------------+---------+------\n");

    for (i = 0; i < count; i++) {
        printf(" %-5d | %-20s | %-20s | %-7d | %-5d\n",
               books[i].id, books[i].name, books[i].author,
               books[i].price, books[i].pages);
    }

    printf("\n Total books: %d\n", count);
    pauseScreen();
}


void searchBook(void) {
    struct book books[MAX_RECORDS];
    int count, i, searchId, found = 0;

    printHeader("SEARCH BOOK");

    printf("\n Enter Book ID to search: ");
    scanf("%d", &searchId);

    count = loadBooks(books, MAX_RECORDS);

    for (i = 0; i < count; i++) {
        if (books[i].id == searchId) {
            printf("\n Book Found!\n");
            printSeparator();
            printf("  ID     : %d\n", books[i].id);
            printf("  Name   : %s\n", books[i].name);
            printf("  Author : %s\n", books[i].author);
            printf("  Price  : %d\n", books[i].price);
            printf("  Pages  : %d\n", books[i].pages);
            printSeparator();
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\n Book with ID %d not found.\n", searchId);
    }

    pauseScreen();
}


void updateBook(void) {
    struct book books[MAX_RECORDS];
    int count, i, updateId, found = 0;

    printHeader("UPDATE BOOK");

    printf("\n Enter Book ID to update: ");
    scanf("%d", &updateId);

    count = loadBooks(books, MAX_RECORDS);

    for (i = 0; i < count; i++) {
        if (books[i].id == updateId) {
            printf("\n Current details:\n");
            printf("  Name: %s | Author: %s | Price: %d | Pages: %d\n",
                   books[i].name, books[i].author, books[i].price, books[i].pages);

            printf("\n Enter new details:\n");
            flushInput();

            printf(" New Name   : ");
            scanf(" %49[^\n]", books[i].name);
            flushInput();

            printf(" New Author : ");
            scanf(" %49[^\n]", books[i].author);
            flushInput();

            printf(" New Price  : ");
            scanf("%d", &books[i].price);

            printf(" New Pages  : ");
            scanf("%d", &books[i].pages);

            saveBooks(books, count);
            printf("\n Book updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\n Book with ID %d not found.\n", updateId);
    }

    pauseScreen();
}


void deleteBook(void) {
    struct book books[MAX_RECORDS];
    int count, i, deleteId, found = 0, confirm;

    printHeader("DELETE BOOK");

    printf("\n Enter Book ID to delete: ");
    scanf("%d", &deleteId);

    count = loadBooks(books, MAX_RECORDS);

    for (i = 0; i < count; i++) {
        if (books[i].id == deleteId) {
            printf("\n Book found: %s by %s\n", books[i].name, books[i].author);
            printf(" Are you sure you want to delete? (1=Yes, 0=No): ");
            scanf("%d", &confirm);

            if (confirm == 1) {
                /* Shift remaining books */
                int j;
                for (j = i; j < count - 1; j++) {
                    books[j] = books[j + 1];
                }
                count--;
                saveBooks(books, count);
                printf("\n Book deleted successfully!\n");
            } else {
                printf("\n Deletion cancelled.\n");
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\n Book with ID %d not found.\n", deleteId);
    }

    pauseScreen();
}


void booksMenu(void) {
    int ch;
    do {
        printHeader("BOOK MANAGEMENT");
        printf("\n 1. Add Book");
        printf("\n 2. View All Books");
        printf("\n 3. Search Book");
        printf("\n 4. Update Book");
        printf("\n 5. Delete Book");
        printf("\n 0. Back to Main Menu");
        printf("\n\n Enter Your Choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: addBook();    break;
            case 2: viewBooks();  break;
            case 3: searchBook(); break;
            case 4: updateBook(); break;
            case 5: deleteBook(); break;
            case 0: break;
            default:
                printf("\n Invalid choice! Please try again.\n");
                pauseScreen();
                break;
        }
    } while (ch != 0);
}


int loadStudents(struct student students[], int maxCount) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    int count = 0;
    if (fp == NULL) return 0;

    while (count < maxCount &&
           fscanf(fp, "%d|%49[^|]|%49[^|]|%d\n",
                  &students[count].id,
                  students[count].name,
                  students[count].course,
                  &students[count].year) == 4) {
        count++;
    }
    fclose(fp);
    return count;
}


void saveStudents(struct student students[], int count) {
    FILE *fp = fopen(STUDENT_FILE, "w");
    int i;
    if (fp == NULL) {
        printf("\n ERROR: Could not open %s for writing!\n", STUDENT_FILE);
        return;
    }
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%d\n",
                students[i].id, students[i].name, students[i].course,
                students[i].year);
    }
    fclose(fp);
}


void addStudent(void) {
    struct student s;
    FILE *fp;

    printHeader("ADD STUDENT");

    printf("\n Enter Student ID : ");
    scanf("%d", &s.id);
    flushInput();

    printf(" Enter Name       : ");
    scanf(" %49[^\n]", s.name);
    flushInput();

    printf(" Enter Course     : ");
    scanf(" %49[^\n]", s.course);
    flushInput();

    printf(" Enter Year       : ");
    scanf("%d", &s.year);

    fp = fopen(STUDENT_FILE, "a");
    if (fp == NULL) {
        printf("\n ERROR: Could not open %s!\n", STUDENT_FILE);
        pauseScreen();
        return;
    }

    fprintf(fp, "%d|%s|%s|%d\n", s.id, s.name, s.course, s.year);
    fclose(fp);

    printf("\n Student added successfully!\n");
    pauseScreen();
}


void viewStudents(void) {
    struct student students[MAX_RECORDS];
    int count, i;

    printHeader("VIEW ALL STUDENTS");

    count = loadStudents(students, MAX_RECORDS);

    if (count == 0) {
        printf("\n No students found. The list is empty.\n");
        pauseScreen();
        return;
    }

    printf("\n %-5s | %-25s | %-20s | %-4s\n", "ID", "Name", "Course", "Year");
    printf(" ------+---------------------------+----------------------+-----\n");

    for (i = 0; i < count; i++) {
        printf(" %-5d | %-25s | %-20s | %-4d\n",
               students[i].id, students[i].name, students[i].course,
               students[i].year);
    }

    printf("\n Total students: %d\n", count);
    pauseScreen();
}


void searchStudent(void) {
    struct student students[MAX_RECORDS];
    int count, i, searchId, found = 0;

    printHeader("SEARCH STUDENT");

    printf("\n Enter Student ID to search: ");
    scanf("%d", &searchId);

    count = loadStudents(students, MAX_RECORDS);

    for (i = 0; i < count; i++) {
        if (students[i].id == searchId) {
            printf("\n Student Found!\n");
            printSeparator();
            printf("  ID     : %d\n", students[i].id);
            printf("  Name   : %s\n", students[i].name);
            printf("  Course : %s\n", students[i].course);
            printf("  Year   : %d\n", students[i].year);
            printSeparator();
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\n Student with ID %d not found.\n", searchId);
    }

    pauseScreen();
}


void updateStudent(void) {
    struct student students[MAX_RECORDS];
    int count, i, updateId, found = 0;

    printHeader("UPDATE STUDENT");

    printf("\n Enter Student ID to update: ");
    scanf("%d", &updateId);

    count = loadStudents(students, MAX_RECORDS);

    for (i = 0; i < count; i++) {
        if (students[i].id == updateId) {
            printf("\n Current details:\n");
            printf("  Name: %s | Course: %s | Year: %d\n",
                   students[i].name, students[i].course, students[i].year);

            printf("\n Enter new details:\n");
            flushInput();

            printf(" New Name   : ");
            scanf(" %49[^\n]", students[i].name);
            flushInput();

            printf(" New Course : ");
            scanf(" %49[^\n]", students[i].course);
            flushInput();

            printf(" New Year   : ");
            scanf("%d", &students[i].year);

            saveStudents(students, count);
            printf("\n Student updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\n Student with ID %d not found.\n", updateId);
    }

    pauseScreen();
}


void deleteStudent(void) {
    struct student students[MAX_RECORDS];
    int count, i, deleteId, found = 0, confirm;

    printHeader("DELETE STUDENT");

    printf("\n Enter Student ID to delete: ");
    scanf("%d", &deleteId);

    count = loadStudents(students, MAX_RECORDS);

    for (i = 0; i < count; i++) {
        if (students[i].id == deleteId) {
            printf("\n Student found: %s (%s)\n", students[i].name, students[i].course);
            printf(" Are you sure you want to delete? (1=Yes, 0=No): ");
            scanf("%d", &confirm);

            if (confirm == 1) {
                int j;
                for (j = i; j < count - 1; j++) {
                    students[j] = students[j + 1];
                }
                count--;
                saveStudents(students, count);
                printf("\n Student deleted successfully!\n");
            } else {
                printf("\n Deletion cancelled.\n");
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\n Student with ID %d not found.\n", deleteId);
    }

    pauseScreen();
}


void studentsMenu(void) {
    int ch;
    do {
        printHeader("STUDENT MANAGEMENT");
        printf("\n 1. Add Student");
        printf("\n 2. View All Students");
        printf("\n 3. Search Student");
        printf("\n 4. Update Student Record");
        printf("\n 5. Delete Student");
        printf("\n 0. Back to Main Menu");
        printf("\n\n Enter Your Choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: addStudent();    break;
            case 2: viewStudents();  break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: break;
            default:
                printf("\n Invalid choice! Please try again.\n");
                pauseScreen();
                break;
        }
    } while (ch != 0);
}



int main(void) {
    int ch;

    do {
        printHeader("LIBRARY MANAGEMENT SYSTEM");
        printf("\n 1. Book Management");
        printf("\n 2. Student Management");
        printf("\n 0. Exit");
        printf("\n\n Enter Your Choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: booksMenu();    break;
            case 2: studentsMenu(); break;
            case 0:
                printf("\n Exiting... Goodbye!\n");
                break;
            default:
                printf("\n Invalid choice! Please try again.\n");
                pauseScreen();
                break;
        }
    } while (ch != 0);

    return 0;
}