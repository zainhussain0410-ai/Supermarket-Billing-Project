#include <stdio.h>
#include <string.h>
#include <time.h>
#include "common.h"
#include "inventory.h"
#include "billing.h"

int cashierLogin(void)
{
    char pin[30];
    int attempts;

    for (attempts = 1; attempts <= 3; attempts++) {
        printf("\nCashier PIN: ");
        if (scanf("%29s", pin) != 1) return 0;
        clearInputBuffer();

        if (strcmp(pin, CASHIER_PIN) == 0) {
            printf("\nLogin successful. Welcome, Cashier!\n");
            return 1;
        }
        printf("Incorrect PIN. Attempts remaining: %d\n", 3 - attempts);
    }
    return 0;
}

void createBill(void)
{
    BillItem bill[MAX_BILL_ITEMS];
    int billCount = 0;
    int id, quantity, index, i, j;
    float subtotal = 0.0f, discount, taxableAmount, tax, total;
    char more = 'n';

    if (productCount == 0) {
        printf("No products are available.\n");
        return;
    }

    printf("\n=============== NEW CUSTOMER BILL ===============\n");
    displayProducts();

    do {
        id = readInt("\nEnter product ID (0 to finish): ");
        if (id == 0) break;

        index = findProductById(id);
        if (index == -1) {
            printf("Unknown product ID. Item not added.\n");
        } else {
            quantity = readInt("Enter quantity: ");

            if (quantity <= 0) {
                printf("Quantity must be greater than zero.\n");
            } else if (quantity > products[index].quantity) {
                printf("Insufficient stock. Available quantity: %d\n",
                       products[index].quantity);
            } else {
                for (j = 0; j < billCount; j++) {
                    if (bill[j].productIndex == index) break;
                }

                if (j < billCount) {
                    if (bill[j].quantity + quantity > products[index].quantity) {
                        printf("Total requested quantity exceeds available stock.\n");
                    } else {
                        bill[j].quantity += quantity;
                        printf("Quantity added to bill.\n");
                    }
                } else if (billCount < MAX_BILL_ITEMS) {
                    bill[billCount].productIndex = index;
                    bill[billCount].quantity = quantity;
                    billCount++;
                    printf("Item added to bill.\n");
                } else {
                    printf("Bill has reached its item limit.\n");
                }
            }
        }

        printf("Add another item? (y/n): ");
        if (scanf(" %c", &more) != 1) more = 'n';
        clearInputBuffer();
    } while (more == 'y' || more == 'Y');

    if (billCount == 0) {
        printf("No items were added. Bill cancelled.\n");
        return;
    }

    printf("\n==================== RECEIPT ====================\n");
    printf("%-25s %-8s %-10s %-10s\n",
           "PRODUCT", "QTY", "PRICE", "AMOUNT");
    printf("-------------------------------------------------\n");

    for (i = 0; i < billCount; i++) {
        index = bill[i].productIndex;
        {
            float amount = products[index].price * bill[i].quantity;
            subtotal += amount;
            printf("%-25s %-8d %-10.2f %-10.2f\n",
                   products[index].name, bill[i].quantity,
                   products[index].price, amount);
        }
    }

    discount = subtotal * DISCOUNT_RATE;
    taxableAmount = subtotal - discount;
    tax = taxableAmount * TAX_RATE;
    total = taxableAmount + tax;

    printf("-------------------------------------------------\n");
    printf("Subtotal:          Rs. %10.2f\n", subtotal);
    printf("Discount (5%%):    -Rs. %10.2f\n", discount);
    printf("Sales tax (5%%):    Rs. %10.2f\n", tax);
    printf("TOTAL PAYABLE:     Rs. %10.2f\n", total);
    printf("=================================================\n");

    for (i = 0; i < billCount; i++) {
        index = bill[i].productIndex;
        products[index].quantity -= bill[i].quantity;
    }

    saveProducts();
    saveSale(subtotal, discount, tax, total);
    printf("Sale saved and inventory updated successfully.\n");
}

void saveSale(float subtotal, float discount, float tax, float total)
{
    FILE *file = fopen("sales.txt", "a");
    time_t now;
    struct tm *localTime;

    if (file == NULL) {
        printf("Warning: Could not save sale record.\n");
        return;
    }

    now = time(NULL);
    localTime = localtime(&now);

    fprintf(file, "%04d-%02d-%02d %02d:%02d:%02d|%.2f|%.2f|%.2f|%.2f\n",
            localTime->tm_year + 1900, localTime->tm_mon + 1,
            localTime->tm_mday, localTime->tm_hour,
            localTime->tm_min, localTime->tm_sec,
            subtotal, discount, tax, total);

    fclose(file);
}
