#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include "Product.h"

class Inventory {
private:
    std::vector<Product> products;

public:
    bool addProduct(const Product& product);

    void displayAllProducts() const;

    Product* findProductById(int id);

    bool removeProduct(int id);
};

#endif