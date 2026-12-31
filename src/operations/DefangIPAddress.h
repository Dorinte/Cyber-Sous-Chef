#pragma once
#include "Operation.h"

class DefangIPAddress : public Operation {
    public:
        std::string get_name() const override {
            return "Defang IP Address";
        }

        std::string get_category() const override {
            return "Networking";
        }

        std::vector<Option> get_options() const override {
            return {};
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
