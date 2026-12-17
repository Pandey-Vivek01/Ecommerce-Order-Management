
#ifndef ORDERMANAGER_H
#define ORDERMANAGER_H

#include "Order.h"
#include <vector>

class OrderManager {
private:
    std::vector<Order> orders;
    int nextOrderId;

public:
    OrderManager();

    bool addOrder(int customerId, std::vector<OrderItem> items);

    Order* findOrderById(int orderId);

    void displayAllOrders() const;

    void displayCustomerOrders(int customerId) const;

    int getTotalOrders() const;
};

#endif
