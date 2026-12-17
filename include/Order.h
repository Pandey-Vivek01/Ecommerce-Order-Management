
#ifndef ORDER_H
#define ORDER_H

#include <vector>
#include "OrderItem.h"

enum class OrderStatus {
    Pending,
    Confirmed,
    Shipped,
    Delivered,
    Cancelled
};

class Order {
private:
    int orderId;
    int customerId;
    std::vector<OrderItem> items;
    double totalAmount;
    OrderStatus status;

public:
    Order(int orderId, int customerId,
          std::vector<OrderItem> items);

    int getOrderId() const;
    int getCustomerId() const;
    double getTotalAmount() const;
    OrderStatus getStatus() const;

    const std::vector<OrderItem>& getItems() const;

    bool updateStatus(OrderStatus newStatus);

    void displayOrderDetails() const;
};

#endif
