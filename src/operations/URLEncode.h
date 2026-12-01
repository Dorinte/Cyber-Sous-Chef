#pragma once
#include "Operation.h"

class URLEncode : public Operation {
    public:
        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Encode all special chars", false }
            };
        }

        std::string get_category() const override {
            return "Data format...";
        }

        std::string get_name() const override {
            return "URL Encode";
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
