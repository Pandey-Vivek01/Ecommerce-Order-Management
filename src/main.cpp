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

    cout << "\nAll tests passed!" << endl;

    return 0;
}