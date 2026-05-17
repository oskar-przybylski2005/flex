#pragma once
#include <functional>
#include "vm_instruction.hpp"

struct Value {
    Type type;
    union {
        double num;
        bool b;
    } data;

    Value() : type(Type::NUM) { data.num = 0.0; }
    Value(double n) : type(Type::NUM) { data.num = n; }
    Value(bool b) : type(Type::BOOL) { data.b = b; }

    bool operator==(const Value& other) const {
        if (type != other.type) return false;
        if (type == Type::NUM) return data.num == other.data.num;
        return data.b == other.data.b;
    }
};

namespace std {
    template <>
    struct hash<Value> {
        size_t operator()(const Value& v) const {
            if (v.type == Type::NUM) return hash<double>{}(v.data.num);
            return hash<bool>{}(v.data.b) ^ 0x9e3779b9;
        }
    };
}
