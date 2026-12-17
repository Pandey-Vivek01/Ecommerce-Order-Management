#include "../include/CartItem.h"
#include <stdexcept>

CartItem :: CartItem(int id , int quantity)
    : productId(id),
      quantity(quantity){
        if(quantity <= 0){
            throw
               std::invalid_argument("Quantity should be greater than zero");
        }
        if(productId == 0){
            throw
             std::invalid_argument("Your product id is not valid");
        }
     }


int CartItem::getProductId()const{
         return productId;
}

int CartItem::getQuantity()const{
    return quantity;
}

bool CartItem::setQuantity(int quantity){
    if(quantity <= 0){
        return false;
    }
    else{
        this->quantity = quantity;
        return true;
    }
}

