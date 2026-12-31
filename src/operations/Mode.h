#pragma once
#include "Operation.h"

class Mode : public Operation {
    public:
        std::string get_category() const override {
            return "Statistics";
        }

        std::string get_name() const override {
            return "Mode";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Delimiter", std::string("Line feed")}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
