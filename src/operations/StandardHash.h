#pragma once
#include "Operation.h"

class StandardHash : public Operation {
    public:
        std::string get_name() const override {
            return "Standard Hash";
        }

        std::string get_category() const override {
            return "Hashing";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Algorithm", std::string("MD5")}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
