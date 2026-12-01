#pragma once
#include "Operation.h"

class ConvertLeetSpeak : public Operation {
    public:
        std::string get_name() const override {
            return "Convert Leet Speak";
        }

        std::string get_category() const override {
            return "Data format...";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"To/from", std::string("Convert to Leet Speak")}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
