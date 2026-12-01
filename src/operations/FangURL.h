#pragma once
#include "Operation.h"

class FangURL : public Operation {
    public:
        std::string get_name() const override {
            return "Fang URL";
        }

        std::string get_category() const override {
            return "Networking";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Restore [.]", true},
                {"Restore hxxp", true},
                {"Restore ://", true}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
