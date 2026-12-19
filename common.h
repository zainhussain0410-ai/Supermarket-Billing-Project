#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>

#define MAX_PRODUCTS 50
#define MAX_BILL_ITEMS 50
#define LOW_STOCK_LEVEL 5
#define DISCOUNT_RATE 0.05f
#define TAX_RATE 0.05f
#define CASHIER_PIN "1234"

typedef struct {
    int id;
    char name[50];
    char category[30];
    float price;
    int quantity;
} Product;

typedef struct {
    int productIndex;
    int quantity;
} BillItem;

extern Product products[MAX_PRODUCTS];
extern int productCount;

void clearInputBuffer(void);
int readInt(const char prompt[]);
float readFloat(const char prompt[]);
void readText(const char prompt[], char text[], int size);

#endif
