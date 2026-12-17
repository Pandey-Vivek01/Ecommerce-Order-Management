#include "../include/Cart.h"
#include <stdexcept>
#include <iostream>

bool Cart::addItem(int productId, int quantity) {

    if (productId <= 0 || quantity <= 0) {
        return false;
    }

    for (CartItem& existing : items) {

        if (existing.getProductId() == productId) {

            int newQuantity = existing.getQuantity() + quantity;

            return existing.setQuantity(newQuantity);
        }
    }

    items.push_back(CartItem(productId, quantity));

    return true;
}


bool Cart::updateQuantity(int productId, int quantity , Inventory& Inventory) {

    if (productId <= 0 || quantity <= 0) {
        return false;
    }

    for (CartItem& existing : items) {

        if (existing.getProductId() == productId) {

            return existing.setQuantity(quantity);
        }
    }

    return false;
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

/*note :: These two expressions are equivalent : it->getProductId() , (*it).getProductId()*/


int Cart::getTotalItems() const{
     int total = 0;

     for(const CartItem& existing : items){
         total += existing.getQuantity();
     }

     return total;
}

void Cart::displayCart() const {

    if (items.empty()) {
        std::cout << "Your cart is empty!\n";
        return;
    }

    std::cout << "--------- Shopping Cart ---------\n";

    for (const CartItem& existing : items) {
        std::cout << "Product ID: "
                  << existing.getProductId() << '\n';

        std::cout << "Quantity: "
                  << existing.getQuantity() << '\n';

        std::cout << "----------------------\n";
    }

    std::cout << "Total Items: " << getTotalItems() << '\n';
}