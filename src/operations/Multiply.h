#pragma once
#include "Operation.h"

class Multiply : public Operation {
    public:
        std::string get_name() const override {
            return "Multiply";
        }

        std::string get_category() const override {
            return "Arithmetic";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Delimiter", std::string("New Line")}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
