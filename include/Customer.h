#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <string>

class Customer {
    private :
      std::string name;
      std::string email;
      std::string phone;
      int customerId;
    
    public :

      Customer(int id , std::string name , std::string email , std::string phone);

    int getCustomerId() const;

    std::string getName() const;

    std::string getEmail() const;

    std::string getPhone() const;

    void displayCustomerDetails() const;

};



#endif