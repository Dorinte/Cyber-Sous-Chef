#pragma once
#include "AffineCipher.h"

class AffineCipherDecode : public AffineCipher {
    public:
        std::string get_category() const override {
            return "Ciphers";
        }

        std::string get_name() const override {
            return "Affine Cipher Decode";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"a", 1},
                {"b", 0}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
