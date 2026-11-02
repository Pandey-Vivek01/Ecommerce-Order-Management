#ifndef CUSTOMER_MANAGER_H
#define CUSTOMER_MANAGER_H

#include <vector>
#include "Customer.h"

class CustomerManager {
private:
    std::vector<Customer> customers;

public:
    bool addCustomer(const Customer& customer);

    Customer* findCustomerById(int id); //It allows us to access the actual customer stored inside the vector., If the customer isn't found, we'll return nullptr

    void displayAllCustomers() const;

    bool removeCustomer(int id);
};

#endif