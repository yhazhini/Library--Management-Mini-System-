#include <stdio.h>
#define MAX 100

typedef struct {
    int id, issued;
    char title[50];
} Book;

typedef struct {
    int bookId, active;
    char borrower[40];
} Loan;

Book books[MAX];
Loan loans[MAX];
int nb = 0, nl = 0;

int findBook(int id) {
    for (int i = 0; i < nb; i++)
        if (books[i].id == id) return i;
    return -1;
}

void addBook(void) {
    int id;
    if (nb == MAX) { puts("Book list full."); return; }
    printf("Book ID: ");
    if (scanf("%d", &id) != 1 || id <= 0) return;
    if (findBook(id) != -1) {
        puts("Duplicate ID."); return;
    }
    books[nb].id = id;
    printf("Title (one word): ");
    if (scanf("%49s", books[nb].title) != 1) return;
    books[nb].issued = 0;
    nb++;
    puts("Book added.");
}

void displayBooks(void) {
    if (!nb) puts("No books.");
    for (int i = 0; i < nb; i++)
        printf("%d %s %s\n", books[i].id, books[i].title,
               books[i].issued ? "Issued" : "Available");
}

void searchBook(void) {
    int id, i;
    printf("Book ID: ");
    if (scanf("%d", &id) != 1) return;
    i = findBook(id);
    if (i < 0) puts("Book not found.");
    else printf("%s - %s\n", books[i].title,
                books[i].issued ? "Issued" : "Available");
}

void issueBook(void) {
    int id, i, j;
    printf("Book ID: ");
    if (scanf("%d", &id) != 1) return;
    i = findBook(id);
    if (i < 0) { puts("Book not found."); return; }
    if (books[i].issued) { puts("Already issued."); return; }
    for (j = 0; j < nl && loans[j].active; j++) {}
    if (j == MAX) { puts("Loan list full."); return; }
    printf("Borrower (one word): ");
    if (scanf("%39s", loans[j].borrower) != 1) return;
    loans[j].bookId = id;
    loans[j].active = 1;
    if (j == nl) nl++;
    books[i].issued = 1;
    puts("Book issued.");
}

void returnBook(void) {
    int id, i;
    printf("Book ID: ");
    if (scanf("%d", &id) != 1) return;
    i = findBook(id);
    if (i < 0 || !books[i].issued) {
        puts("No issued book with this ID."); return;
    }
    for (int j = 0; j < nl; j++)
        if (loans[j].active && loans[j].bookId == id) {
            loans[j].active = 0;
            books[i].issued = 0;
            puts("Book returned."); return;
        }
}

int main(void) {
    int choice;
    do {
        puts("\n1.Add  2.Display  3.Search");
        puts("4.Issue  5.Return  6.Exit");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: puts("Thank you."); break;
            default: puts("Invalid choice.");
        }
    } while (choice != 6);
    return 0;
}
