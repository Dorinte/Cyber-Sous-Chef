#pragma once
#include "Operation.h"

class ExtractEmailAddresses : public Operation {
    public:
        std::string get_category() const override {
            return "Networking";
        }

        std::string get_name() const override {
            return "Extract email addresses";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Display total", false},
                {"Sort", false},
                {"Unique", false}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
