
#include "../include/OrderManager.h"
#include <iostream>
#include <utility>

OrderManager::OrderManager()
    : nextOrderId(1) {
}

bool OrderManager::addOrder(int customerId,
                            std::vector<OrderItem> items) {
    try {
        Order newOrder(nextOrderId, customerId, std::move(items));

        orders.push_back(std::move(newOrder));

        nextOrderId++;
        return true;
    }
    catch (const std::invalid_argument&) {
        return false;
    }
}

Order* OrderManager::findOrderById(int orderId) {
    for (Order& order : orders) {
        if (order.getOrderId() == orderId) {
            return &order;
        }
    }

    return nullptr;
}

void OrderManager::displayAllOrders() const {
    if (orders.empty()) {
        std::cout << "No orders available!\n";
        return;
    }

    for (const Order& order : orders) {
        order.displayOrderDetails();
    }
}

void OrderManager::displayCustomerOrders(int customerId) const {
    bool found = false;

    for (const Order& order : orders) {
        if (order.getCustomerId() == customerId) {
            order.displayOrderDetails();
            found = true;
        }
    }

    if (!found) {
        std::cout << "No orders found for this customer!\n";
    }
}

int OrderManager::getTotalOrders() const {
    return static_cast<int>(orders.size());
}
