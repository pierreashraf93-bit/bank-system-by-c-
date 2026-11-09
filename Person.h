#pragma once

#include <string>

class Person {
private:
    int id;
    std::string name;
    std::string password;

protected:
    // Lets derived classes (Admin) apply their own name-length rule.
    Person(int id, const std::string& name, const std::string& password,
        int minNameLength, int maxNameLength);

    // Validates and stores the name using the given length limits.
    bool setNameWithLimits(const std::string& name,
        int minLength, int maxLength);

public:
    Person(int id, const std::string& name, const std::string& password);
    virtual ~Person() = default;

    void setId(int id);
    virtual bool setName(const std::string& name);
    bool setPassword(const std::string& password);

    int getId() const;
    const std::string& getName() const;
    const std::string& getPassword() const;

    virtual void display() const;
};

