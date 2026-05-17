#pragma once

enum class Type {
    NUM,
    BOOL
};

struct Value {
    Type type;
    union {
        double num;
        bool b;
    } data;

    Value() : type(Type::NUM) { data.num = 0.0; }
    Value(double n) : type(Type::NUM) { data.num = n; }
    Value(bool b) : type(Type::BOOL) { data.b = b; }
};
