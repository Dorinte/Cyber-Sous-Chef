#pragma once
#include "Operation.h"

class ToMorseCode : public Operation {
    public:
        std::string get_name() const override {
            return "To Morse Code";
        }

        std::string get_category() const override {
            return "Convert to...";
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
