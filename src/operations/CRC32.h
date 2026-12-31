#pragma once
#include "Operation.h"

class CRC32 : public Operation {
    public:
        std::string get_category() const override {
            return "Hashing";
        }

        std::string get_name() const override {
            return "CRC Checksum";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Algorithm", std::string("CRC-32")}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
