#include "../include/Inventory.h"
#include <iostream>

bool Inventory::addProduct(const Product& product) {

    // Step 1: Check for duplicate product ID

    for (const Product& existingProduct : products) {

        if (existingProduct.getProductId() == product.getProductId()) {
            std::cout << "Product already exists!\n";
            return false;
        }
    }

    // Step 2: Add product to vector

    products.push_back(product);

    std::cout << "Product added successfully!\n";

    return true;
}

void Inventory::displayAllProducts() const {

    if (products.empty()) {
        std::cout << "Inventory is empty!\n";
        return;
    }

    for (const Product& product : products) {
        product.displayProductDetails();
        std::cout << "----------------------\n";
    }
}

Product* Inventory::findProductById(int id) {

    for (Product& product : products) {

        if (product.getProductId() == id) {
            return &product;
        }
    }

    return nullptr;
}


bool Inventory::removeProduct(int id) {

    for (auto it = products.begin(); it != products.end(); ++it) {

        if (it->getProductId() == id) {

            products.erase(it);

            std::cout << "Product removed successfully!\n";

            return true;
        }
    }

    std::cout << "Product not found!\n";

    return false;
}