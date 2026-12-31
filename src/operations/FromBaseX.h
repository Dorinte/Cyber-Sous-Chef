#pragma once
#include "Operation.h"

//Test cases. Should pring "Hello"
//Base 8: 110 145 154 154 157
//Base 10: 72 101 108 108 111
//Base 32: 91imor3f
class FromBaseX : public Operation {
public:
    std::vector<Option> get_options() const override {
        return std::vector<Option> {
            {"Base", 10 }
        };
    }

    std::string get_category() const override {
        return "Convert from...";
    }

    std::string get_name() const override {
        return "From BaseX";
    }

    std::string transform(std::string input, std::vector<OptionValue> values) override;

    long long lPow(int base, int power);
};
