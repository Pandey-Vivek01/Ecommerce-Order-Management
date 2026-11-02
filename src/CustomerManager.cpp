#include "../include/CustomerManager.h"
#include <iostream>
#include <stdexcept>


bool CustomerManager::addCustomer(const Customer& customer){
    for(const Customer& existing : customers){
        if(existing.getCustomerId() == customer.getCustomerId()){
            return false;
        }
    }
    
    customers.push_back(customer);

    return true;

}
// syntax => ReturnType ClassName::FunctionName(parameters)
Customer* CustomerManager::findCustomerById(int id) {

    for (Customer& existing : customers) {

        if (existing.getCustomerId() == id) {
            return &existing;
        }
    }

    return nullptr;
}

void CustomerManager::displayAllCustomers() const {

    if (customers.empty()) {
        std::cout << "No customers found!\n";
        return;
    }

    for (const Customer& existing : customers) {
        existing.displayCustomerDetails();
        std::cout << "----------------------\n";
    }
}


bool CustomerManager::removeCustomer(int id) {

    for (auto it = customers.begin(); it != customers.end(); ++it) {

        if (it->getCustomerId() == id) {

            customers.erase(it);

            return true;
        }
    }

    return false;
}