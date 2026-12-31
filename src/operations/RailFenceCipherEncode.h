#pragma once
#include "RailFenceCipher.h"

class RailFenceCipherEncode : public RailFenceCipher {
    public:
        std::string get_category() const override {
            return "Ciphers";
        }

        std::string get_name() const override {
            return "Rail Fence Cipher Encode";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Key", 2},
                {"Offset", 0}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;

    private:
        static void validate_options(const std::string& input, int key, int offset) {
            if (key < 2) {
                throw std::invalid_argument("Key has to be at least 2");
            } else if (static_cast<std::size_t>(key) > input.size()) {
                throw std::invalid_argument("Key should be smaller than or equal to the plain text length");
            }
            if (offset < 0) {
                throw std::invalid_argument("Offset has to be a positive integer");
            }
        }
};
