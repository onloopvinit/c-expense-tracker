#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 500
#define FILE_NAME "expenses.txt"

typedef struct {
    char date[15];
    char category[30];
    char description[50];
    float amount;
} Expense;

Expense expenses[MAX_EXPENSES];
int expenseCount = 0;

// Function Prototypes
void loadExpenses();
void saveExpenses();
void addExpense();
void viewExpenses();
void categorySummary();
void clearInputBuffer();

int main() {
    int choice;
    loadExpenses();

    while (1) {
        printf("\n=====================================\n");
        printf("      PERSONAL EXPENSE TRACKER       \n");
        printf("=====================================\n");
        printf("1. Add New Expense\n");
        printf("2. View All Expenses\n");
        printf("3. Category-wise Summary\n");
        printf("4. Exit\n");
        printf("-------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                addExpense();
                break;
            case 2:
                viewExpenses();
                break;
            case 3:
                categorySummary();
                break;
            case 4:
                saveExpenses();
                printf("Expenses saved. Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void loadExpenses() {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        return; // File doesn't exist yet on first run
    }

    expenseCount = 0;
    while (expenseCount < MAX_EXPENSES &&
           fscanf(file, "%14[^|]|%29[^|]|%49[^|]|%f\n",
                  expenses[expenseCount].date,
                  expenses[expenseCount].category,
                  expenses[expenseCount].description,
                  &expenses[expenseCount].amount) == 4) {
        expenseCount++;
    }
    fclose(file);
}

void saveExpenses() {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        printf("Error: Could not save data to file.\n");
        return;
    }

    for (int i = 0; i < expenseCount; i++) {
        fprintf(file, "%s|%s|%s|%.2f\n",
                expenses[i].date,
                expenses[i].category,
                expenses[i].description,
                expenses[i].amount);
    }
    fclose(file);
}

void addExpense() {
    if (expenseCount >= MAX_EXPENSES) {
        printf("Storage full! Cannot add more expenses.\n");
        return;
    }

    Expense e;
    printf("\nEnter Date (DD-MM-YYYY): ");
    fgets(e.date, sizeof(e.date), stdin);
    e.date[strcspn(e.date, "\n")] = '\0';

    printf("Enter Category (Food/Travel/Bills/Other): ");
    fgets(e.category, sizeof(e.category), stdin);
    e.category[strcspn(e.category, "\n")] = '\0';

    printf("Enter Description: ");
    fgets(e.description, sizeof(e.description), stdin);
    e.description[strcspn(e.description, "\n")] = '\0';

    printf("Enter Amount (Rs.): ");
    while (scanf("%f", &e.amount) != 1 || e.amount < 0) {
        printf("Invalid amount. Enter a positive number: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    expenses[expenseCount++] = e;
    saveExpenses();
    printf("Expense added successfully!\n");
}

void viewExpenses() {
    if (expenseCount == 0) {
        printf("\nNo expenses recorded yet.\n");
        return;
    }

    float total = 0;
    printf("\n------------------------------------------------------------------------\n");
    printf("%-4s %-12s %-15s %-25s %10s\n", "No.", "Date", "Category", "Description", "Amount");
    printf("------------------------------------------------------------------------\n");

    for (int i = 0; i < expenseCount; i++) {
        printf("%-4d %-12s %-15s %-25s Rs.%7.2f\n",
               i + 1,
               expenses[i].date,
               expenses[i].category,
               expenses[i].description,
               expenses[i].amount);
        total += expenses[i].amount;
    }

    printf("------------------------------------------------------------------------\n");
    printf("Total Expenses: Rs. %.2f\n", total);
}

void categorySummary() {
    if (expenseCount == 0) {
        printf("\nNo expenses to summarize.\n");
        return;
    }

    char searchCat[30];
    float catTotal = 0;
    int found = 0;

    printf("\nEnter Category to filter: ");
    fgets(searchCat, sizeof(searchCat), stdin);
    searchCat[strcspn(searchCat, "\n")] = '\0';

    printf("\nExpenses in category '%s':\n", searchCat);
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < expenseCount; i++) {
        if (strcasecmp(expenses[i].category, searchCat) == 0) {
            printf("%-12s | %-25s | Rs. %.2f\n",
                   expenses[i].date,
                   expenses[i].description,
                   expenses[i].amount);
            catTotal += expenses[i].amount;
            found = 1;
        }
    }

    if (!found) {
        printf("No records found for this category.\n");
    } else {
        printf("----------------------------------------------------------\n");
        printf("Category Total: Rs. %.2f\n", catTotal);
    }
}