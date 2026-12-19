#ifndef INVENTORY_H
#define INVENTORY_H

void initializeProducts(void);
void loadProducts(void);
void saveProducts(void);
void displayProducts(void);
void searchProduct(void);
void addProduct(void);
void updateProduct(void);
void deleteProduct(void);
int findProductById(int id);

#endif
