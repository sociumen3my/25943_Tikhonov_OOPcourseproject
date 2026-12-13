#pragma once
#include <iosfwd>
#include <string>

/// A person with a name and an ID. Courier adds a current order to this class.
class Person {
protected:
    /// The ID must be at least 1.
    int id;

    /// The name must fit on one line.
    std::string name;

    /// Write the ID and name. A child class can add more details.
    virtual void write(std::ostream& out) const;
public:
    /// Set the ID and name. An ID below 1, a blank name or a line break causes a
    /// DeliveryError.
    Person(int id, std::string name);

    /// Allow safe cleanup through a pointer to Person.
    virtual ~Person() = default;

    /// Copy the ID and name into a new person.
    Person(const Person&) = default;

    /// Copy the ID and name to this person.
    Person& operator=(const Person&) = default;

    /// Move the data to a new person.
    Person(Person&&) noexcept = default;

    /// Move the data to this person.
    Person& operator=(Person&&) noexcept = default;

    /// Get the ID.
    int getId() const { return id; }

    /// Read the name.
    const std::string& getName() const { return name; }

    /// Print one line in the console.
    void print() const;

    /// Write the person to a stream. For a courier, include the work status.
    friend std::ostream& operator<<(std::ostream& out, const Person& person);
};
