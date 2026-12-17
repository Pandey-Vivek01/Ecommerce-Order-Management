#ifndef CARTITEM_H
#define CARTITEM_H

class CartItem {
   private:
       int productId;
       int quantity;
   public:
    CartItem(int id , int quantity);

    int getProductId() const;

    int getQuantity() const;

    bool setQuantity(int quantity);
};

#endif