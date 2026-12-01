#pragma once
#include "Operation.h"

class FromHexOperation : public Operation {
    public:
        std::string get_name() const override {
            return "From Hex";
        }

        std::string get_category() const override {
            return "Convert from...";
        }

        // all logic goes in here
        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
