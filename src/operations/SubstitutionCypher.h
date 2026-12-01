#pragma once
#include "Operation.h"

class SubstitutionCypher : public Operation {
    public:
        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"From String", std::string("abcdefghijklmnopqrstuvwxyz")},
                {"To String", std::string("abcdefghijklmnopqrstuvwxyz")},
                {"Include Casing", true}
            };
        }

        std::string get_name() const override {
            return "Substitution Cypher";
        }

        std::string get_category() const override {
            return "Ciphers";
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
