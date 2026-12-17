
#include "../include/Cart.h"
#include "../include/OrderManager.h"
#include <cassert>
#include <iostream>

int main() {
    Inventory inventory;
    Cart cart;
    OrderManager orderManager;

    // Add products with limited stock
    Product laptop(101, "Laptop", 55000, 5);
    Product mouse(102, "Mouse", 800, 3);

    assert(inventory.addProduct(laptop));
    assert(inventory.addProduct(mouse));

    // --------------------------------
    // TEST 1: Insufficient stock
    // --------------------------------

    assert(cart.addItem(101, 2, inventory));
    assert(cart.addItem(102, 3, inventory));

    // Reduce mouse stock externally to simulate stock shortage
    Product* mouseProduct = inventory.findProductById(102);
    assert(mouseProduct != nullptr);
    assert(mouseProduct->reduceStock(1));

    // Checkout should fail because only 2 mice remain
    assert(!cart.checkout(501, inventory, orderManager));

    // Cart should remain unchanged
    assert(cart.getTotalItems() == 5);

    // No order should be created
    assert(orderManager.getTotalOrders() == 0);

    // Laptop stock must remain unchanged
    assert(inventory.findProductById(101)->getStockQuantity() == 5);

    // Mouse stock remains at 2
    assert(inventory.findProductById(102)->getStockQuantity() == 2);

    // --------------------------------
    // TEST 2: Invalid customer ID
    // --------------------------------

    assert(!cart.checkout(0, inventory, orderManager));

    assert(cart.getTotalItems() == 5);
    assert(orderManager.getTotalOrders() == 0);

    // --------------------------------
    // TEST 3: Empty cart
    // --------------------------------

    Cart emptyCart;

    assert(!emptyCart.checkout(501, inventory, orderManager));

    assert(orderManager.getTotalOrders() == 0);

    // --------------------------------
    // Final results
    // --------------------------------

    std::cout << "\nAll checkout failure tests passed!\n";

    std::cout << "Cart items preserved: "
              << cart.getTotalItems() << '\n';

    std::cout << "Orders created: "
              << orderManager.getTotalOrders() << '\n';

    std::cout << "Laptop stock: "
              << inventory.findProductById(101)->getStockQuantity() << '\n';

    std::cout << "Mouse stock: "
              << inventory.findProductById(102)->getStockQuantity() << '\n';

    return 0;
}





