#include "../include/Product.h"
#include <stdexcept>
#include <iostream>

    Product :: Product(int id, std::string n, double p, int stock)
        : productId(id),
          name(n),
          price(p),
          stockQuantity(stock) {

        if (price <= 0) {
            throw std::invalid_argument("Price must be greater than zero");
        }

        if (stockQuantity < 0) {
            throw std::invalid_argument("Stock cannot be negative");
        }
    }

int Product::getProductId() const {
    return productId;
}

/*Notice the const after the parentheses.

It means this member function promises not to modify the object's state.*/

const std::string& Product::getName() const {
    return name;
}

double Product::getPrice() const {
    return price;
}

int Product::getStockQuantity() const {
    return stockQuantity;
}

bool Product::reduceStock(int quantity) {
    if (quantity <= 0 || quantity > stockQuantity) {
        return false;
    }

    stockQuantity -= quantity;
    return true;
}

bool Product::restoreStock(int quantity) {
    if (quantity <= 0) {
        return false;
    }

    stockQuantity += quantity;
    return true;
}

bool Product::updatePrice(double newPrice) {
    if (newPrice <= 0) {
        return false;
    }

    price = newPrice;
    return true;
}

void Product::displayProductDetails() const {
    std::cout << "Product ID: " << productId << '\n';
    std::cout << "Product Name: " << name << '\n';
    std::cout << "Price: " << price << '\n';
    std::cout << "Stock: " << stockQuantity << '\n';
}


/*Product:: is the scope resolution operator.

It tells the compiler:

"This function belongs to the Product class."

Without it, the compiler would treat getPrice() as an ordinary function rather than a member function definition.
*/