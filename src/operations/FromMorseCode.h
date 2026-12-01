#pragma once
#include "Operation.h"

class FromMorseCode : public Operation {
    public:
        std::string get_name() const override {
            return "From Morse Code";
        }

        std::string get_category() const override {
            return "Convert from...";
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
