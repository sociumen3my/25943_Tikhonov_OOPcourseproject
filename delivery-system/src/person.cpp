#include "person.h"
#include "validation.h"
#include <iostream>
#include <utility>

Person::Person(int id, std::string name) : id(id), name(std::move(name)) {
    if (id <= 0 || !validText(this->name))
        throw DeliveryError("Invalid person id or name");
}

void Person::write(std::ostream& out) const {
    out << "Person #" << id << " | name: " << name;
}

std::ostream& operator<<(std::ostream& out, const Person& person) {
    person.write(out);
    return out;
}

void Person::print() const {
    std::cout << *this << '\n';
}
