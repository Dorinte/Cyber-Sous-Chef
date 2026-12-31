#pragma once
#include "Operation.h"

class ShannonEntropy : public Operation {
    public:
        std::string get_category() const override {
            return "Statistics";
        }

        std::string get_name() const override {
            return "Entropy";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Visualisation", std::string("Shannon scale")}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
