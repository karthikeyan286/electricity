
#include <stdio.h>
#include <stdlib.h>

struct Customer {
    int id;
    char name[50];
    int units;
    float bill;
};

// Function declarations
float calculateBill(int units);
void addCustomer();
void viewCustomers();
void searchCustomer();

int main() {
    int choice;

    while (1) {
        printf("\n====================================\n");
        printf("   ELECTRICITY BILLING SYSTEM\n");
        printf("====================================\n");
        printf("1. Add Customer\n");
        printf("2. View All Customers\n");
        printf("3. Search Customer\n");
        printf("4. Exit\n");
        printf("====================================\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addCustomer();
                break;

            case 2:
                viewCustomers();
                break;

            case 3:
                searchCustomer();
                break;

            case 4:
                printf("Thank you for using the system!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

// Calculate electricity bill using slab rates
float calculateBill(int units) {
    float bill = 0;

    if (units <= 100) {
        bill = units * 1.50;
    }
    else if (units <= 200) {
        bill = (100 * 1.50) +
               (units - 100) * 2.50;
    }
    else if (units <= 300) {
        bill = (100 * 1.50) +
               (100 * 2.50) +
               (units - 200) * 4.00;
    }
    else {
        bill = (100 * 1.50) +
               (100 * 2.50) +
               (100 * 4.00) +
               (units - 300) * 6.00;
    }

    return bill;
}

// Add customer details
void addCustomer() {
    struct Customer c, temp;

    FILE *fp = fopen("customers.dat", "ab+");

    if (fp == NULL) {
        printf("Unable to open file!\n");
        return;
    }

    printf("\nEnter Customer ID: ");

    if (scanf("%d", &c.id) != 1 || c.id <= 0) {
        printf("Invalid customer ID!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    rewind(fp);

    while (fread(&temp, sizeof(temp), 1, fp) == 1) {
        if (temp.id == c.id) {
            printf("Customer ID already exists!\n");
            fclose(fp);
            return;
        }
    }

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", c.name);

    printf("Enter Units Consumed: ");

    if (scanf("%d", &c.units) != 1 || c.units < 0) {
        printf("Invalid unit consumption!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    c.bill = calculateBill(c.units);

    fseek(fp, 0, SEEK_END);
    fwrite(&c, sizeof(c), 1, fp);

    printf("\nCustomer added successfully!\n");
    printf("Electricity Bill: Rs. %.2f\n", c.bill);

    fclose(fp);
}

// Display all customers
void viewCustomers() {
    struct Customer c;

    FILE *fp = fopen("customers.dat", "rb");

    if (fp == NULL) {
        printf("No customer records found!\n");
        return;
    }

    printf("\n=========== CUSTOMER DETAILS ===========\n");
    printf("%-10s %-20s %-10s %-10s\n",
           "ID", "Name", "Units", "Bill");

    printf("----------------------------------------\n");

    while (fread(&c, sizeof(c), 1, fp) == 1) {
        printf("%-10d %-20s %-10d Rs. %.2f\n",
               c.id, c.name, c.units, c.bill);
    }

    fclose(fp);
}

// Search customer by ID
void searchCustomer() {
    struct Customer c;
    int id, found = 0;

    FILE *fp = fopen("customers.dat", "rb");

    if (fp == NULL) {
        printf("No customer records found!\n");
        return;
    }

    printf("Enter Customer ID to search: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    while (fread(&c, sizeof(c), 1, fp) == 1) {
        if (c.id == id) {
            printf("\n========== ELECTRICITY BILL ==========\n");
            printf("Customer ID   : %d\n", c.id);
            printf("Customer Name : %s\n", c.name);
            printf("Units Consumed: %d\n", c.units);
            printf("Total Bill    : Rs. %.2f\n", c.bill);
            printf("======================================\n");

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Customer not found!\n");
    }

    fclose(fp);
}
