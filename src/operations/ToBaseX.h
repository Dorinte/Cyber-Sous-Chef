#pragma once
#include "Operation.h"

//Can get to "lo World" for base 32 before hitting the integer limit
//Really quickly hits the integer limit. I'm not sure how to fix that.
class ToBaseX : public Operation {
    public:
        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                { "Base", 10 },
            };
        }

        std::string get_name() const override {
            return "To BaseX";
        }

        std::string get_category() const override {
            return "Convert to...";
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;

        long long lPow(int base, int power);
};
