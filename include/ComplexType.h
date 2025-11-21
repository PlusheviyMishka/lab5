#ifndef COMPLEXTYPE_H
#define COMPLEXTYPE_H

#include <string>
#include <iostream>

struct ComplexType {
    int id;
    double value;
    std::string name;
    
    ComplexType(int i = 0, double v = 0.0, const std::string& n = "") 
        : id(i), value(v), name(n) {}
    
    bool operator==(const ComplexType& other) const {
        return id == other.id && value == other.value && name == other.name;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const ComplexType& ct) {
        return os << "ComplexType{id: " << ct.id << ", value: " << ct.value 
                  << ", name: " << ct.name << "}";
    }
};

#endif