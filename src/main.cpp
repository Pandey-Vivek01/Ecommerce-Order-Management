/*
#include <iostream>
#include <cassert>
#include "../include/Product.h"

using namespace std;

int main() {

    Product p1(101, "Laptop", 55000, 10);

    assert(p1.getStockQuantity() == 10);

    assert(p1.reduceStock(3) == true);
    assert(p1.getStockQuantity() == 7);

    assert(p1.reduceStock(20) == false);
    assert(p1.getStockQuantity() == 7);

    assert(p1.reduceStock(-2) == false);
    assert(p1.getStockQuantity() == 7);

    assert(p1.reduceStock(0) == false);
    assert(p1.getStockQuantity() == 7);

    p1.displayProductDetails();

    try {
        Product p2(101, "Laptop", -5000, 10);
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Error: " << e.what() << '\n';
    }

    cout << "\nAll tests passed!" << endl;

    return 0;
}
    */

#include <iostream>
#include <cassert>
#include "../include/Inventory.h"

int main() {

    Inventory inventory;

    Product p1(101, "Laptop", 55000, 10);
    Product p2(102, "Keyboard", 1500, 20);
    Product p3(103, "Mouse", 800, 30);

    assert(inventory.addProduct(p1));
    assert(inventory.addProduct(p2));
    assert(inventory.addProduct(p3));

    // Duplicate ID test
    Product p4(102, "Gaming Keyboard", 3000, 5);
    assert(!inventory.addProduct(p4));

    // Display all products
    std::cout << "\n===== INVENTORY =====\n";
    inventory.displayAllProducts();

    // Search existing product
    Product* found = inventory.findProductById(102);

    if (found != nullptr) {
       std::cout << "Product found!\n";
       std::cout << found->getName() << '\n';
       std::cout << found->getPrice() << '\n';
    }

    // Search non-existing product
    Product* missing = inventory.findProductById(999);

    if (missing == nullptr) {
      std::cout << "Product not found!\n";
    }


    // Remove an existing product
    assert(inventory.removeProduct(102) == true);

    // Verify it no longer exists
    assert(inventory.findProductById(102) == nullptr);

    // Try removing the same product again
    assert(inventory.removeProduct(102) == false);

    // Verify another product still exists
    assert(inventory.findProductById(101) != nullptr);

    std::cout << "\nAll removal tests passed!\n";

    std::cout << "\nAll tests passed!\n";

    return 0;
}