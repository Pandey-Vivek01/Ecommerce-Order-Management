
#include "../include/Cart.h"
#include <iostream>

bool Cart::addItem(int productId, int quantity, Inventory& inventory) {
    if (productId <= 0 || quantity <= 0) {
        return false;
    }

    Product* product = inventory.findProductById(productId);

    if (product == nullptr) {
        return false;
    }

    int availableStock = product->getStockQuantity();

    for (CartItem& existing : items) {
        if (existing.getProductId() == productId) {
            int currentQuantity = existing.getQuantity();

            if (quantity > availableStock - currentQuantity) {
                return false;
            }

            return existing.setQuantity(currentQuantity + quantity);
        }
    }

    if (quantity > availableStock) {
        return false;
    }

    items.push_back(CartItem(productId, quantity));
    return true;
}

bool Cart::updateQuantity(int productId, int newQuantity,
                          Inventory& inventory) {
    if (productId <= 0 || newQuantity <= 0) {
        return false;
    }

    Product* product = inventory.findProductById(productId);

    if (product == nullptr ||
        newQuantity > product->getStockQuantity()) {
        return false;
    }

    for (CartItem& existing : items) {
        if (existing.getProductId() == productId) {
            return existing.setQuantity(newQuantity);
        }
    }

    return false;
}

double Cart::getTotalPrice(Inventory& inventory) const {
    double total = 0.0;

    for (const CartItem& item : items) {
        Product* product = inventory.findProductById(item.getProductId());

        if (product == nullptr) {
            return 0.0;
        }

        total += product->getPrice() * item.getQuantity();
    }

    return total;
}

bool Cart::removeItem(int productId) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (it->getProductId() == productId) {
            items.erase(it);
            return true;
        }
    }

    return false;
}

int Cart::getTotalItems() const {
    int total = 0;

    for (const CartItem& item : items) {
        total += item.getQuantity();
    }

    return total;
}

void Cart::displayCart() const {
    if (items.empty()) {
        std::cout << "Your cart is empty!\n";
        return;
    }

    std::cout << "--------- Shopping Cart ---------\n";

    for (const CartItem& item : items) {
        std::cout << "Product ID: " << item.getProductId() << '\n';
        std::cout << "Quantity: " << item.getQuantity() << '\n';
        std::cout << "----------------------\n";
    }

    std::cout << "Total Items: " << getTotalItems() << '\n';
}
