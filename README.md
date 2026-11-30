# c-expense-tracker
A menu-driven Personal Expense Tracker in C featuring struct records, category-wise analytics, input validation, and persistent file storage.
# Personal Expense Tracker (C)

A lightweight, console-based **Personal Expense Tracker** written in **C** for tracking daily expenses, viewing category-wise spending summaries, deleting entries, and persisting data across runs using file I/O.

Built as a first-semester B.Tech Computer Science and Engineering project at **UPES, Dehradun**.

---

## Features

- **Add Expense:** Log a new expense with ID, date (`DD-MM-YYYY`), category, amount (in INR), and a short note.
- **View All Expenses:** Display all saved transactions in a formatted table along with total expenditure.
- **Category-Wise Summary:** Calculate total spending per category (e.g., Food, Travel, Academics, Hostel, Misc).
- **Delete Expense:** Remove an entry by its transaction ID and update persistent storage.
- **File Persistence:** Automatically loads existing records on startup and saves changes to `expenses.dat`.
- **Input Validation:** Handles missing data files on first run, rejects non-positive amounts, and guards against buffer overflow.

---

## C Concepts Demonstrated

- **Structures (`struct Expense`):** Bundles transaction fields (`id`, `date`, `category`, `amount`, `note`) into a single logical record.
- **Arrays & Pointers:** Stores records in an in-memory array and passes pointers to modular helper functions.
- **File Handling (`FILE *`):** Uses `fopen()`, `fread()`, and `fwrite()` for binary persistence.
- **Control Flow & Modularity:** Menu loop powered by `do-while` and `switch-case` with separate functions for each operation.

---

## Project Structure

```text
c-expense-tracker/
├── main.c          # Source code for the expense tracker
├── expenses.dat    # Generated automatically at runtime for saved records
└── README.md       # Project documentation
