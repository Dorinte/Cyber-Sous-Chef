#pragma once
#include "Operation.h"

class Wrap : public Operation {
    public:
        std::string get_name() const override {
            return "Wrap";
        }

        std::string get_category() const override {
            return "Data format...";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Line Width", 4}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
