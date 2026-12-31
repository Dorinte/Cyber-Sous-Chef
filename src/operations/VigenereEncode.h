#pragma once
#include "VigenereCipher.h"

class VigenereEncode : public VigenereCipher {
    public:
        std::string get_category() const override {
            return "Ciphers";
        }

        std::string get_name() const override {
            return "Vigenère Encode";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Key", std::string("")}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};
