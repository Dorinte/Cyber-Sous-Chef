#pragma once
#include "Operation.h"

class ConvertIPFormat : public Operation {
    public:
        std::string get_name() const override {
            return "Convert IP Format";
        }

        std::string get_category() const override {
            return "Networking";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Input format", std::string("Dotted Decimal")},
                {"Output format", std::string("Decimal")}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
