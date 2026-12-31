#pragma once
#include "Operation.h"

class CaesarShift : public Operation {
    public:
        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Shift", 1}
            };
        }

        std::string get_name() const override {
            return "Caesar Shift";
        }

        std::string get_category() const override {
            return "Ciphers";
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
