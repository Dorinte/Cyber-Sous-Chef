#pragma once
#include "Operation.h"

class StandardDeviation : public Operation {
    public:
        std::string get_category() const override {
            return "Statistics";
        }

        std::string get_name() const override {
            return "Standard Deviation";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Delimiter", std::string("Line feed")}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
