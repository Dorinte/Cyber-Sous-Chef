#pragma once
#include "Operation.h"

class DefangURL : public Operation {
    public:
        std::string get_name() const override {
            return "Defang URL";
        }

        std::string get_category() const override {
            return "Networking";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Escape dots", true},
                {"Escape http", true},
                {"Escape ://", true}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
