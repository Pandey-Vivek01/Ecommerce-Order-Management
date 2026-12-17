
#include "../include/Cart.h"
#include <cassert>
#include <iostream>

int main() {
    Inventory inventory;
    Cart cart;

    // 1. Add products to inventory
    Product laptop(101, "Laptop", 55000, 10);
    Product mouse(102, "Mouse", 800, 20);

    assert(inventory.addProduct(laptop));
    assert(inventory.addProduct(mouse));

    // 2. Add items to cart
    assert(cart.addItem(101, 2, inventory));
    assert(cart.addItem(102, 3, inventory));

    // 3. Test total quantity
    assert(cart.getTotalItems() == 5);

    // 4. Test total price
    assert(cart.getTotalPrice(inventory) == 112400);

    // 5. Test adding the same product again
    assert(cart.addItem(101, 1, inventory));
    assert(cart.getTotalItems() == 6);
    assert(cart.getTotalPrice(inventory) == 167400);

    // 6. Test invalid product ID
    assert(!cart.addItem(999, 1, inventory));

    // 7. Test stock limit
    assert(!cart.addItem(101, 8, inventory));

    // 8. Test updating quantity
    assert(cart.updateQuantity(101, 4, inventory));
    assert(cart.getTotalItems() == 7);
    assert(cart.getTotalPrice(inventory) == 222400);

    // 9. Test invalid quantity update
    assert(!cart.updateQuantity(101, 11, inventory));
    assert(!cart.updateQuantity(101, 0, inventory));

    // 10. Test removing an item
    assert(cart.removeItem(102));
    assert(cart.getTotalItems() == 4);
    assert(cart.getTotalPrice(inventory) == 220000);

    // 11. Test removing a nonexistent item
    assert(!cart.removeItem(999));

    // 12. Display final cart
    std::cout << "\nAll Cart tests passed!\n\n";
    cart.displayCart();

    std::cout << "\nFinal Cart Total: Rs. "
              << cart.getTotalPrice(inventory) << '\n';

    return 0;
}
