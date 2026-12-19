#ifndef BILLING_H
#define BILLING_H

int cashierLogin(void);
void createBill(void);
void saveSale(float subtotal, float discount, float tax, float total);

#endif
