#pragma once
#include <map>
#include <string>
#include <stdexcept>
#include <iostream>
#include <any> // C++17

class Environment {
public:
    void define(const std::string& name, std::any value) {
        values[name] = value;
    }

    std::any get(const std::string& name) {
        if (values.count(name)) {
            return values[name];
        }
        throw std::runtime_error("Undefined gift '" + name + "'.");
    }

private:
    std::map<std::string, std::any> values;
};
