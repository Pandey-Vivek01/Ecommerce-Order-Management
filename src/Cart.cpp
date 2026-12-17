
#include "../include/Cart.h"
#include "../include/OrderManager.h"

#include <iostream>
#include <utility>
#include <vector>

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
        Product* product =
            inventory.findProductById(item.getProductId());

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

bool Cart::checkout(int customerId, Inventory& inventory,
                    OrderManager& orderManager) {

    // Step 1: Validate customer and cart
    if (customerId <= 0 || items.empty()) {
        return false;
    }

    // Step 2: Prepare order items before modifying inventory
    std::vector<OrderItem> orderItems;
    orderItems.reserve(items.size());

    for (const CartItem& item : items) {
        Product* product =
            inventory.findProductById(item.getProductId());

        if (product == nullptr ||
            item.getQuantity() <= 0 ||
            item.getQuantity() > product->getStockQuantity()) {
            return false;
        }

        orderItems.emplace_back(
            product->getProductId(),
            product->getName(),
            product->getPrice(),
            item.getQuantity()
        );
    }

    // Step 3: Reserve rollback storage before stock deduction
    std::vector<Product*> deductedProducts;
    deductedProducts.reserve(items.size());

    // Step 4: Deduct stock
    for (const CartItem& item : items) {
        Product* product =
            inventory.findProductById(item.getProductId());

        if (product == nullptr ||
            !product->reduceStock(item.getQuantity())) {

            // Restore all previously deducted stock
            for (std::size_t i = 0; i < deductedProducts.size(); ++i) {
                deductedProducts[i]->restoreStock(
                    items[i].getQuantity()
                );
            }

            return false;
        }

        deductedProducts.push_back(product);
    }

    // Step 5: Create order, rolling back stock if creation fails
    try {
        if (!orderManager.addOrder(customerId, std::move(orderItems))) {

            for (std::size_t i = 0; i < deductedProducts.size(); ++i) {
                deductedProducts[i]->restoreStock(
                    items[i].getQuantity()
                );
            }

            return false;
        }
    }
    catch (...) {
        // Restore inventory before propagating the exception
        for (std::size_t i = 0; i < deductedProducts.size(); ++i) {
            deductedProducts[i]->restoreStock(
                items[i].getQuantity()
            );
        }

        throw;
    }

    // Step 6: Clear cart only after successful order creation
    items.clear();

    return true;
}



