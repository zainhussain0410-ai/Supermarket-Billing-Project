#include <stdio.h>
#include <string.h>
#include "common.h"
#include "inventory.h"

Product products[MAX_PRODUCTS];
int productCount = 0;

void initializeProducts(void)
{
    Product initial[MAX_PRODUCTS] = {
        {101, "Rice 1kg", "Grocery", 320.00f, 30},
        {102, "Wheat Flour 1kg", "Grocery", 180.00f, 25},
        {103, "Sugar 1kg", "Grocery", 170.00f, 30},
        {104, "Cooking Oil 1L", "Grocery", 520.00f, 20},
        {105, "Cooking Ghee 1kg", "Grocery", 560.00f, 18},
        {106, "Salt 800g", "Grocery", 60.00f, 40},
        {107, "Tea 190g", "Grocery", 450.00f, 15},
        {108, "Lentils 1kg", "Grocery", 280.00f, 20},
        {109, "Spaghetti 500g", "Grocery", 160.00f, 25},
        {110, "Ketchup 500g", "Grocery", 220.00f, 18},
        {111, "Masala Pack", "Grocery", 90.00f, 35},
        {112, "Oats 500g", "Grocery", 350.00f, 12},
        {113, "Milk 1L", "Dairy-Bakery", 280.00f, 30},
        {114, "Bread", "Dairy-Bakery", 150.00f, 25},
        {115, "Eggs Dozen", "Dairy-Bakery", 360.00f, 20},
        {116, "Butter 200g", "Dairy-Bakery", 300.00f, 15},
        {117, "Cheese 200g", "Dairy-Bakery", 420.00f, 10},
        {118, "Yogurt 500g", "Dairy-Bakery", 180.00f, 20},
        {119, "Cream 200ml", "Dairy-Bakery", 190.00f, 12},
        {120, "Bun Pack", "Dairy-Bakery", 100.00f, 20},
        {121, "Mineral Water 1.5L", "Beverages", 100.00f, 40},
        {122, "Orange Juice 1L", "Beverages", 250.00f, 15},
        {123, "Apple Juice 1L", "Beverages", 260.00f, 15},
        {124, "Cola 1.5L", "Beverages", 180.00f, 25},
        {125, "Lemon Drink 1.5L", "Beverages", 170.00f, 20},
        {126, "Green Tea Pack", "Beverages", 300.00f, 12},
        {127, "Coffee 100g", "Beverages", 550.00f, 10},
        {128, "Energy Drink", "Beverages", 220.00f, 15},
        {129, "Biscuits", "Snacks", 80.00f, 30},
        {130, "Potato Chips", "Snacks", 100.00f, 25},
        {131, "Chocolate Bar", "Snacks", 120.00f, 20},
        {132, "Candy Pack", "Snacks", 70.00f, 30},
        {133, "Nimco Pack", "Snacks", 90.00f, 20},
        {134, "Popcorn Pack", "Snacks", 110.00f, 15},
        {135, "Cup Cake", "Snacks", 100.00f, 18},
        {136, "Wafer Pack", "Snacks", 60.00f, 25},
        {137, "Detergent 1kg", "Household", 400.00f, 15},
        {138, "Dishwashing Liquid", "Household", 220.00f, 18},
        {139, "Floor Cleaner 1L", "Household", 280.00f, 12},
        {140, "Toilet Cleaner", "Household", 250.00f, 10},
        {141, "Tissue Box", "Household", 150.00f, 25},
        {142, "Garbage Bags", "Household", 130.00f, 20},
        {143, "Laundry Soap", "Household", 100.00f, 30},
        {144, "Bath Soap", "Personal Care", 120.00f, 25},
        {145, "Shampoo Pantene", "Personal Care", 450.00f, 12},
        {146, "Toothpaste", "Personal Care", 180.00f, 20},
        {147, "Toothbrush", "Personal Care", 100.00f, 20},
        {148, "Face Wash", "Personal Care", 350.00f, 10},
        {149, "Hair Oil", "Personal Care", 220.00f, 15},
        {150, "Hand Wash", "Personal Care", 200.00f, 18}
    };

    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        products[i] = initial[i];
    }
    productCount = MAX_PRODUCTS;
}

void loadProducts(void)
{
    FILE *file = fopen("products.txt", "r");
    char line[200];

    if (file == NULL) {
        initializeProducts();
        saveProducts();
        return;
    }

    productCount = 0;
    while (fgets(line, sizeof(line), file) != NULL &&
           productCount < MAX_PRODUCTS) {
        Product p;
        if (sscanf(line, "%d|%49[^|]|%29[^|]|%f|%d",
                   &p.id, p.name, p.category, &p.price, &p.quantity) == 5) {
            products[productCount++] = p;
        }
    }
    fclose(file);

    if (productCount == 0) {
        initializeProducts();
        saveProducts();
    }
}

void saveProducts(void)
{
    FILE *file = fopen("products.txt", "w");
    int i;

    if (file == NULL) {
        printf("Error: Could not save product file.\n");
        return;
    }

    for (i = 0; i < productCount; i++) {
        fprintf(file, "%d|%s|%s|%.2f|%d\n",
                products[i].id, products[i].name,
                products[i].category, products[i].price,
                products[i].quantity);
    }
    fclose(file);
}

void displayProducts(void)
{
    int i;
    printf("\n---------------- PRODUCT CATALOGUE ----------------\n");
    printf("%-6s %-25s %-17s %-10s %-8s\n",
           "ID", "NAME", "CATEGORY", "PRICE", "STOCK");
    printf("---------------------------------------------------\n");

    for (i = 0; i < productCount; i++) {
        printf("%-6d %-25s %-17s %-10.2f %-8d\n",
               products[i].id, products[i].name,
               products[i].category, products[i].price,
               products[i].quantity);
    }
}

int findProductById(int id)
{
    int i;
    for (i = 0; i < productCount; i++) {
        if (products[i].id == id) return i;
    }
    return -1;
}

void searchProduct(void)
{
    int id = readInt("Enter product ID to search: ");
    int index = findProductById(id);

    if (index == -1) {
        printf("Product ID not found.\n");
    } else {
        printf("\nProduct found:\n");
        printf("ID: %d\nName: %s\nCategory: %s\nPrice: Rs. %.2f\nStock: %d\n",
               products[index].id, products[index].name,
               products[index].category, products[index].price,
               products[index].quantity);
    }
}

void addProduct(void)
{
    Product p;

    if (productCount >= MAX_PRODUCTS) {
        printf("Catalogue is full. Maximum capacity is 50 products.\n");
        return;
    }

    p.id = readInt("Enter new product ID: ");
    if (findProductById(p.id) != -1) {
        printf("That product ID already exists.\n");
        return;
    }

    readText("Enter product name: ", p.name, sizeof(p.name));
    readText("Enter category: ", p.category, sizeof(p.category));
    p.price = readFloat("Enter product price: ");
    p.quantity = readInt("Enter available stock: ");

    if (p.price <= 0 || p.quantity < 0) {
        printf("Invalid price or stock. Product was not added.\n");
        return;
    }

    products[productCount++] = p;
    saveProducts();
    printf("Product added successfully.\n");
}

void updateProduct(void)
{
    int id = readInt("Enter product ID to update: ");
    int index = findProductById(id);

    if (index == -1) {
        printf("Product ID not found.\n");
        return;
    }

    printf("Current product: %s | Price: %.2f | Stock: %d\n",
           products[index].name, products[index].price,
           products[index].quantity);

    readText("Enter new product name: ",
             products[index].name, sizeof(products[index].name));
    readText("Enter new category: ",
             products[index].category, sizeof(products[index].category));
    products[index].price = readFloat("Enter new price: ");
    products[index].quantity = readInt("Enter new stock quantity: ");

    if (products[index].price <= 0 || products[index].quantity < 0) {
        printf("Invalid values. Please correct this product using Update.\n");
        return;
    }

    saveProducts();
    printf("Product updated successfully.\n");
}

void deleteProduct(void)
{
    int id = readInt("Enter product ID to delete: ");
    int index = findProductById(id);
    int i;

    if (index == -1) {
        printf("Product ID not found.\n");
        return;
    }

    for (i = index; i < productCount - 1; i++) {
        products[i] = products[i + 1];
    }
    productCount--;
    saveProducts();
    printf("Product deleted successfully.\n");
}
