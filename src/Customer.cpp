#include "../include/Customer.h"
#include <iostream> // <iostream> is needed for displaying customer details.
#include <stdexcept> // provides exceptions for invalid customer data.


Customer::Customer(int id, std::string name,
                   std::string email, std::string phone)
    : name(name),
      email(email),
      phone(phone),
      customerId(id) {

    if (customerId <= 0) {
        throw std::invalid_argument("Customer Id must be positive");
    }

    if (this->name.empty()) {
        throw std::invalid_argument("Customer name cannot be empty");
    }

    if (this->email.empty()) {
        throw std::invalid_argument("Customer email cannot be empty");
    }
}


int Customer::getCustomerId() const{
    return customerId;
}

std::string Customer::getName() const{
    return name;
}

std::string Customer::getEmail() const {
    return email;
}

std::string Customer::getPhone() const {
    return phone;
}

void Customer::displayCustomerDetails() const {
    std::cout << "Customer ID: " << customerId << '\n';
    std::cout << "Name: " << name << '\n';
    std::cout << "Email: " << email << '\n';
    std::cout << "Phone: " << phone << '\n';
}

/*
Why do we validate these values inside the constructor instead of allowing an invalid Customer object to be created and validating it later inside CustomerManager?

Interview point: A class should protect its own invariants. CustomerManager should manage customers, while Customer should protect the validity of an individual customer.
*/


/*Class	                Responsibility

  ..Customer	            ->Ensure an individual customer has valid data.
  ..CustomerManager	    ->Manage multiple customers and prevent duplicate IDs.*/
