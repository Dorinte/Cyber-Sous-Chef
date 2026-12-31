#pragma once
#include "Operation.h"

class ToBinaryOperation : public Operation {
    public:
        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Deliminator", std::string("")}
            };
        }

        std::string get_name() const override {
            return "To Binary";
        }

        std::string get_category() const override {
            return "Convert to...";
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
