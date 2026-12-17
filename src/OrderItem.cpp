
#include "../include/OrderItem.h"
#include <stdexcept>
#include <utility>

OrderItem::OrderItem(int id, std::string name,
                     double price, int qty)
    : productId(id),
      productName(std::move(name)),
      unitPrice(price),
      quantity(qty) {

    if (productId <= 0) {
        throw std::invalid_argument("Product ID must be positive");
    }

    if (productName.empty()) {
        throw std::invalid_argument("Product name cannot be empty");
    }

    if (unitPrice <= 0) {
        throw std::invalid_argument("Unit price must be positive");
    }

    if (quantity <= 0) {
        throw std::invalid_argument("Quantity must be positive");
    }
}

int OrderItem::getProductId() const {
    return productId;
}

std::string OrderItem::getProductName() const {
    return productName;
}

double OrderItem::getUnitPrice() const {
    return unitPrice;
}

int OrderItem::getQuantity() const {
    return quantity;
}

double OrderItem::getSubtotal() const {
    return unitPrice * quantity;
}
