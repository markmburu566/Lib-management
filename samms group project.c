#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[100];
    char author[100];
    int qty;
    float price;
};

void menu();
void addBook();
void viewBooks();
void calculateInventoryValue();

int main() {
    int choice;
    while (1) {
        menu();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n');
            continue;
        }
        switch (choice) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: calculateInventoryValue(); break;
            case 4: exit(0);
            default: printf("Invalid choice.\n");
        }
    }
    return 0;
}

void menu() {
    printf("\n---Bookstore Management System ---\n");
    printf("1. Add a new book\n");
    printf("2. View all books\n");
    printf("3. Calculate Inventory Grand Total\n");
    printf("4. Exit\n");
}

void addBook() {
    struct Book b;
    FILE *fp = fopen("library_data.txt", "ab");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }
    printf("Enter book ID: ");
    scanf("%d", &b.id);
    printf("Enter book title: ");
    scanf(" %[^\n]s", b.title);
    printf("Enter book author: ");
    scanf(" %[^\n]s", b.author);
    printf("Enter quantity: ");
    scanf("%d", &b.qty);
    printf("Enter price: ");
    scanf("%f", &b.price);

    fwrite(&b, sizeof(struct Book), 1, fp);
    fclose(fp);
    printf("Book added successfully.\n");
}

void viewBooks() {
    struct Book b;
    FILE *fp = fopen("library_data.txt", "rb");
    if (fp == NULL) {
        printf("No books found.\n");
        return;
    }
    printf("\n%-5s | %-20s | %-15s | %-5s | %-10s | %-10s\n", "ID", "Title", "Author", "Qty", "Price", "Total");
    printf("------------------------------------------------------------------------------\n");

    while (fread(&b, sizeof(struct Book), 1, fp)) {
        float total = b.qty * b.price;
        printf("%-5d | %-20.20s | %-15.15s | %-5d | $%-9.2f | $%-9.2f\n",
                b.id, b.title, b.author, b.qty, b.price, total);
    }
    fclose(fp);
}

void calculateInventoryValue() {
    struct Book b;
    FILE *fp = fopen("library_data.txt", "rb");
    float grandTotal = 0.0;
    int totalBooks = 0;

    if (fp == NULL) {
        printf("No books found to calculate value.\n");
        return;
    }

    while (fread(&b, sizeof(struct Book), 1, fp)) {
        grandTotal += (b.qty * b.price);
        totalBooks += b.qty;
    }

    printf("\n===================================\n");
    printf("   INVENTORY SUMMARY\n");
    printf("===================================\n");
    printf("Total physical books: %d\n", totalBooks);
    printf("Grand Total Value:    $%.2f\n", grandTotal);
    printf("===================================\n");

    fclose(fp);
}
