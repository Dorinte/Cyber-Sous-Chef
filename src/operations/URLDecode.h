#pragma once
#include "Operation.h"

class URLDecode : public Operation {
    public:
        std::string get_name() const override {
            return "URL Decode";
        }

        std::string get_category() const override {
            return "Data format...";
        }

        //Am I even using this right? How will we implement this user-side?
        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Treat + as space", false}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
