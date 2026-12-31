#pragma once
#include "Operation.h"

class AtbashCipher : public Operation {
    public:
        std::string get_category() const override {
            return "Ciphers";
        }

        std::string get_name() const override {
            return "Atbash Cipher";
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
