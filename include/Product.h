// #ifndef PRODUCT_H
// #define PRODUCT_H
// #include <iostream>
// #include <string>
// #include <cassert>
// using namespace std;

// class Product {
// private:
//     int productId;
//     string name;
//     double price;
//     int stockQuantity;

// public:
//     // Constructor
//     /*
//     Product(int productId , string name , double price , int stockQuantity){
//         this->productId = productId;
//         this->name = name;
//         this->price = price;
//         this->stockQuantity = stockQuantity;
//     }
//     */
    
//     Product(int productId, string name, double price, int stockQuantity)
//     : productId(productId),
//       name(name),
//       price(price),
//       stockQuantity(stockQuantity) {}

//       //Improvement: In production C++, prefer a member initializer list:

//     // Getters

//     int getProductId() const{
//         return productId;
//     }

//     int getStockQuantity() const{
//         return stockQuantity;
//     }

//     double getPrice() const{
//         return price;
//     }

//     string getName() const{
//         return name;
//     }

//     // Reduce stock

//    bool reduceStock(int quantity) {

//       if (quantity <= 0 || quantity > stockQuantity) {
//         return false;
//       }

//       stockQuantity -= quantity;

//       return true;
//     }

//     // Display product details

//     void displayProductDetails() const{
//         cout << "ProductId : " << productId << endl;
//         cout <<"ProductName : " << name << endl;
//         cout <<"Price : " << price << endl;
//         cout << "StockQuantity : " << stockQuantity << endl;
//     }
// };








/* Final*/

// /* #ifndef PRODUCT_H {PRODUCT_H undefined → condition true → process Product class.}
//    #define PRODUCT_H {PRODUCT_H defined → condition false → skip Product class.} 
//    :=> both of its purpose is to prevent the same header file from being included multiple times in a single compilation unit.
// */

// #ifndef PRODUCT_H // PRODUCT_H => It's simply a unique macro name chosen by the programmer. We could also write another name
// #define PRODUCT_H

// #include <string>
// #include <iostream>

// class Product {
// private:
//     int productId;
//     std::string name; // std identifies the namespace and string identifies the class inside that namespace., This explicitly tells the compiler to find string inside the std namespace.
//     //using namespace std : This makes names from the std namespace available without writing the prefix.
//    /* Why do we prefer std::string in header files? Imagine another programmer includes your Product.h file , it can introduce all the standard namespace names into that programmer's scope.
//    ,This may cause naming conflicts with other libraries or user-defined identifiers. */
//     double price;
//     int stockQuantity;

// public:

//     Product(int productId, std::string name,
//             double price, int stockQuantity)
//         : productId(productId),
//           name(name),
//           price(price),
//           stockQuantity(stockQuantity) {}

//     int getProductId() const {
//         return productId;
//     }

//     int getStockQuantity() const {
//         return stockQuantity;
//     }

//     double getPrice() const {
//         return price;
//     }

//     std::string getName() const {
//         return name;
//     }

//     bool reduceStock(int quantity) {
//         if (quantity <= 0 || quantity > stockQuantity) {
//             return false;
//         }

//         stockQuantity -= quantity;
//         return true;
//     }

//     void displayProductDetails() const{
//         std::cout << "ProductId : " << productId << std::endl;
//         std::cout <<"ProductName : " << name << std::endl;
//         std::cout <<"Price : " << price << std::endl;
//         std::cout << "StockQuantity : " << stockQuantity << std::endl;
//     };
// };

// #endif //#endif closes a preprocessor conditional directive.
// //One important distinction: #ifndef, #define, and #endif are processed by the preprocessor before actual compilation.



/*Consider our getter:
int getStockQuantity() const {
    return stockQuantity;
}


The const after the parentheses means:

This member function will not modify the object's ordinary non-mutable data members through this.

Let's compare two situations.
Situation A: Getter without const
class Product {
private:
    int stockQuantity;

public:
    Product(int stock) : stockQuantity(stock) {}

    int getStockQuantity() {
        return stockQuantity;
    }
};


Now consider:
const Product p1(10);

cout << p1.getStockQuantity();


Compilation error
Why?

Because p1 is a constant object, and C++ does not allow a non-const member function to be called on it.

Even though the getter only reads data, the compiler cannot assume that the function won't modify the object.*/




#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

class Product {
private:
    int productId;
    std::string name;
    double price;
    int stockQuantity;

public:
    Product(int id, std::string n, double p, int stock);

    int getProductId() const;
    const std::string& getName() const; // pass by refrence to avoid unnecessary coppying , not using for int and double because they are very small
    double getPrice() const;
    int getStockQuantity() const;

    bool reduceStock(int quantity);
    bool restoreStock(int quantity);
    bool updatePrice(double newPrice);

    void displayProductDetails() const;
};

#endif