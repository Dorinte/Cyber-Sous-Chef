#pragma once
#include "Operation.h"

class Subtract : public Operation {
    public:
        std::string get_name() const override {
            return "Subtract";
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
