#pragma once
#include "Operation.h"

class FromBinaryOperation : public Operation {
    public:
        std::string get_name() const override {
            return "From Binary";
        }

        std::string get_category() const override {
            return "Convert from...";
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
