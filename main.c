#include <stdio.h>
#include "common.h"
#include "inventory.h"
#include "billing.h"
#include "reports.h"

static void mainMenu(void)
{
    int choice;

    do {
        printf("\n============== MAIN MENU ==============\n");
        printf("1. View all products\n");
        printf("2. Search product\n");
        printf("3. Add new product\n");
        printf("4. Update product\n");
        printf("5. Delete product\n");
        printf("6. Create customer bill\n");
        printf("7. Low-stock report\n");
        printf("8. Daily sales report\n");
        printf("9. Save and exit\n");
        printf("=======================================\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: displayProducts(); break;
            case 2: searchProduct(); break;
            case 3: addProduct(); break;
            case 4: updateProduct(); break;
            case 5: deleteProduct(); break;
            case 6: createBill(); break;
            case 7: lowStockReport(); break;
            case 8: dailySalesReport(); break;
            case 9:
                saveProducts();
                printf("Inventory saved.\n");
                break;
            default:
                printf("Invalid choice. Please select 1 to 9.\n");
        }
    } while (choice != 9);
}

int main(void)
{
    printf("============================================\n");
    printf("          SUPERMARKET BILLING SYSTEM\n");
    printf("============================================\n");

    loadProducts();

    if (!cashierLogin()) {
        printf("\nToo many incorrect attempts. Program closed.\n");
        return 0;
    }

    mainMenu();

    saveProducts();
    printf("\nThank you for using the system!\n");
    return 0;
}
