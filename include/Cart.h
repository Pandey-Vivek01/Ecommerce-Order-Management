
#ifndef CART_H
#define CART_H

#include <vector>
#include "CartItem.h"
#include "Inventory.h"

class OrderManager;

class Cart {
private:
    std::vector<CartItem> items;

public:
    bool addItem(int productId, int quantity, Inventory& inventory);

    bool updateQuantity(int productId, int newQuantity,
                        Inventory& inventory);

    double getTotalPrice(Inventory& inventory) const;

    bool removeItem(int productId);

    void displayCart() const;

    int getTotalItems() const;

    bool checkout(int customerId, Inventory& inventory,
                  OrderManager& orderManager);
};

#endif





/*Why store productId instead of a Product object?
This is an important design decision.

Suppose a product's price changes from ₹55,000 to ₹50,000. If the cart stores an old copy of the Product object, it may use the outdated price.

Instead, our cart will store the product ID and quantity. Whenever we need product details, we'll look up the current product in Inventory.

This also avoids storing pointers into a vector, which can become invalid when the vector changes.*/
