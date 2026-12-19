#include <stdio.h>
#include <string.h>
#include <time.h>
#include "common.h"
#include "reports.h"

void lowStockReport(void)
{
    int i, found = 0;

    printf("\n============= LOW-STOCK REPORT =============\n");
    printf("Products with stock of %d or less:\n", LOW_STOCK_LEVEL);

    for (i = 0; i < productCount; i++) {
        if (products[i].quantity <= LOW_STOCK_LEVEL) {
            printf("ID: %d | %-25s | Stock: %d\n",
                   products[i].id, products[i].name,
                   products[i].quantity);
            found = 1;
        }
    }

    if (!found) printf("No low-stock products.\n");
}

void dailySalesReport(void)
{
    FILE *file = fopen("sales.txt", "r");
    char line[250], date[11], today[11];
    int year, month, day, hour, minute, second;
    float subtotal, discount, tax, total;
    float dailyTotal = 0.0f;
    int transactions = 0;
    time_t now = time(NULL);
    struct tm *localTime = localtime(&now);

    if (file == NULL) {
        printf("No sales records found yet.\n");
        return;
    }

    sprintf(today, "%04d-%02d-%02d",
            localTime->tm_year + 1900,
            localTime->tm_mon + 1,
            localTime->tm_mday);

    while (fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(line, "%4d-%2d-%2d %2d:%2d:%2d|%f|%f|%f|%f",
                   &year, &month, &day, &hour, &minute, &second,
                   &subtotal, &discount, &tax, &total) == 10) {
            sprintf(date, "%04d-%02d-%02d", year, month, day);
            if (strcmp(date, today) == 0) {
                dailyTotal += total;
                transactions++;
            }
        }
    }

    fclose(file);

    printf("\n============= DAILY SALES REPORT =============\n");
    printf("Date: %s\n", today);
    printf("Number of transactions: %d\n", transactions);
    printf("Total sales: Rs. %.2f\n", dailyTotal);
}
