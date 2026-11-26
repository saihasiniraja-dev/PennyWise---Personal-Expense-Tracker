// PennyWise - Personal Expense Tracker (simple version)
// date format: DD-MM-YYYY   category: one word (food, rent, travel...)
// compile: gcc expense_tracker_simple.c -o tracker

#include <stdio.h>
#include <string.h>

#define MAX 500

struct expense {
    int id;
    char date[11];
    char category[20];
    float amount;
    char desc[50];
};

struct expense list[MAX];
int n = 0;          // number of expenses
float budget = 0;   // monthly budget


// first line of data.txt is the budget, rest are expenses
// returns 1 if the file existed, 0 if this is the very first run
int load_data() {
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) return 0;   // no file yet, so first run

    fscanf(fp, "%f", &budget);
    while (n < MAX && fscanf(fp, "%d %s %s %f %[^\n]", &list[n].id, list[n].date,
           list[n].category, &list[n].amount, list[n].desc) == 5) {
        n++;
    }
    fclose(fp);
    return 1;
}

// fancy welcome screen, only shown the very first time
void welcome_screen() {
    printf("\n");
    printf("  ============================================\n");
    printf("  |                                          |\n");
    printf("  |            P E N N Y W I S E             |\n");
    printf("  |      ~ your pocket-sized money diary ~   |\n");
    printf("  |                                          |\n");
    printf("  ============================================\n");
    printf("\n  Welcome aboard! Track it. Tame it. Save it.\n");
    printf("  Tip: dates are DD-MM-YYYY and categories are one word.\n");
}

void save_data() {
    FILE *fp = fopen("data.txt", "w");
    if (fp == NULL) {
        printf("Could not save!\n");
        return;
    }

    fprintf(fp, "%.2f\n", budget);
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d %s %s %.2f %s\n", list[i].id, list[i].date,
                list[i].category, list[i].amount, list[i].desc);
    }
    fclose(fp);
}


void add_expense() {
    if (n >= MAX) {
        printf("List is full!\n");
        return;
    }

    struct expense e;

    if (n == 0) e.id = 1;
    else e.id = list[n - 1].id + 1;

    printf("Date (DD-MM-YYYY): ");
    scanf("%10s", e.date);
    printf("Category: ");
    scanf("%19s", e.category);
    printf("Amount: ");
    scanf("%f", &e.amount);
    printf("Description: ");
    scanf(" %49[^\n]", e.desc);    // the space at the start skips the leftover enter

    list[n] = e;
    n++;
    save_data();
    printf("Expense added!\n");
}

void view_all() {
    float total = 0;

    if (n == 0) {
        printf("No expenses yet.\n");
        return;
    }

    printf("\nID   Date        Category    Amount    Description\n");
    for (int i = 0; i < n; i++) {
        printf("%-4d %-11s %-11s %-9.2f %s\n", list[i].id, list[i].date,
               list[i].category, list[i].amount, list[i].desc);
        total += list[i].amount;
    }
    printf("\nTotal spent: %.2f\n", total);
}

void search_category() {
    char cat[20];
    int found = 0;

    printf("Category to search: ");
    scanf("%19s", cat);

    for (int i = 0; i < n; i++) {
        if (strcmp(list[i].category, cat) == 0) {
            printf("%-4d %-11s %-11s %-9.2f %s\n", list[i].id, list[i].date,
                   list[i].category, list[i].amount, list[i].desc);
            found = 1;
        }
    }

    if (found == 0) printf("Nothing found in '%s'.\n", cat);
}

void monthly_summary() {
    char month[8];
    float total = 0;

    printf("Month (MM-YYYY): ");
    scanf("%7s", month);

    printf("\n--- Summary for %s ---\n", month);

    for (int i = 0; i < n; i++) {
        // date + 3 skips "DD-", so we compare only "MM-YYYY"
        if (strcmp(list[i].date + 3, month) != 0) continue;

        total += list[i].amount;

        // was this category already printed earlier in this month?
        int seen = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(list[j].date + 3, month) == 0 &&
                strcmp(list[j].category, list[i].category) == 0) {
                seen = 1;
            }
        }
        if (seen) continue;

        // first time we see this category, so add up all of it
        float cat_total = 0;
        for (int k = 0; k < n; k++) {
            if (strcmp(list[k].date + 3, month) == 0 &&
                strcmp(list[k].category, list[i].category) == 0) {
                cat_total += list[k].amount;
            }
        }
        printf("%-12s %.2f\n", list[i].category, cat_total);
    }

    if (total == 0) {
        printf("No expenses in this month.\n");
        return;
    }

    printf("Total: %.2f\n", total);

    if (budget > 0) {
        if (total > budget) printf("Over budget by %.2f!\n", total - budget);
        else printf("%.2f left in budget.\n", budget - total);
    } else {
        printf("(set a budget to compare)\n");
    }
}

void delete_expense() {
    int id, pos = -1;

    printf("ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < n; i++) {
        if (list[i].id == id) pos = i;
    }

    if (pos == -1) {
        printf("No expense with that ID.\n");
        return;
    }

    // move everything after it one step back
    for (int i = pos; i < n - 1; i++) {
        list[i] = list[i + 1];
    }
    n--;

    save_data();
    printf("Deleted.\n");
}

void set_budget() {
    printf("Monthly budget: ");
    scanf("%f", &budget);
    save_data();
    printf("Budget saved.\n");
}


int main() {
    int choice;

    if (load_data() == 0) {
        welcome_screen();
        save_data();    // creates data.txt so the welcome screen doesn't show again
    }

    while (1) {
        printf("\n===== PENNYWISE: EXPENSE TRACKER =====\n");
        printf("1. Add expense\n");
        printf("2. View all\n");
        printf("3. Search by category\n");
        printf("4. Monthly summary\n");
        printf("5. Delete expense\n");
        printf("6. Set budget\n");
        printf("0. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) break;   // stop if user types letters

        if (choice == 1) add_expense();
        else if (choice == 2) view_all();
        else if (choice == 3) search_category();
        else if (choice == 4) monthly_summary();
        else if (choice == 5) delete_expense();
        else if (choice == 6) set_budget();
        else if (choice == 0) break;
        else printf("Invalid choice.\n");
    }

    printf("Bye!\n");
    return 0;
}
