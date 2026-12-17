
#include "../include/Order.h"
#include <iostream>
#include <stdexcept>
#include <utility>

Order::Order(int id, int customerId,
             std::vector<OrderItem> orderItems)
    : orderId(id),
      customerId(customerId),
      items(std::move(orderItems)),
      totalAmount(0.0),
      status(OrderStatus::Pending) {

    if (orderId <= 0) {
        throw std::invalid_argument("Order ID must be positive");
    }

    if (customerId <= 0) {
        throw std::invalid_argument("Customer ID must be positive");
    }

    if (items.empty()) {
        throw std::invalid_argument("Order must contain at least one item");
    }

    for (const OrderItem& item : items) {
        totalAmount += item.getSubtotal();
    }
}

int Order::getOrderId() const {
    return orderId;
}

int Order::getCustomerId() const {
    return customerId;
}

double Order::getTotalAmount() const {
    return totalAmount;
}

OrderStatus Order::getStatus() const {
    return status;
}

const std::vector<OrderItem>& Order::getItems() const {
    return items;
}

bool Order::updateStatus(OrderStatus newStatus) {
    if (status == OrderStatus::Pending &&
        newStatus == OrderStatus::Confirmed) {
        status = newStatus;
        return true;
    }

    if (status == OrderStatus::Confirmed &&
        newStatus == OrderStatus::Shipped) {
        status = newStatus;
        return true;
    }

    if (status == OrderStatus::Shipped &&
        newStatus == OrderStatus::Delivered) {
        status = newStatus;
        return true;
    }

    if ((status == OrderStatus::Pending ||
         status == OrderStatus::Confirmed) &&
        newStatus == OrderStatus::Cancelled) {
        status = newStatus;
        return true;
    }

    return false;
}

void Order::displayOrderDetails() const {
    std::cout << "\n========== ORDER DETAILS ==========\n";

    std::cout << "Order ID: " << orderId << '\n';
    std::cout << "Customer ID: " << customerId << '\n';

    std::cout << "\nPurchased Items:\n";

    for (const OrderItem& item : items) {
        std::cout << "Product: " << item.getProductName() << '\n';
        std::cout << "Product ID: " << item.getProductId() << '\n';
        std::cout << "Unit Price: Rs. " << item.getUnitPrice() << '\n';
        std::cout << "Quantity: " << item.getQuantity() << '\n';
        std::cout << "Subtotal: Rs. " << item.getSubtotal() << '\n';
        std::cout << "-----------------------------\n";
    }

    std::cout << "Total Amount: Rs. " << totalAmount << '\n';

    std::cout << "===================================\n";
}
