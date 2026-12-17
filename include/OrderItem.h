
#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <string>

class OrderItem {
private:
    int productId;
    std::string productName;
    double unitPrice;
    int quantity;

public:
    OrderItem(int id, std::string name, double price, int qty);

    int getProductId() const;
    std::string getProductName() const;
    double getUnitPrice() const;
    int getQuantity() const;

    double getSubtotal() const;
};

#endif
