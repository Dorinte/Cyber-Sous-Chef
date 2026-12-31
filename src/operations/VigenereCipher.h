#pragma once
#include "Operation.h"
#include <cctype>

class VigenereCipher : public Operation {
    protected:
        std::string transform_vigenere(std::string input, const std::string& key, bool decode) {
            if (key.empty()) {
                throw std::invalid_argument("No key entered");
            }

            for (char c : key) {
                if (!std::isalpha(static_cast<unsigned char>(c))) {
                    throw std::invalid_argument("The key must consist only of letters");
                }
            }

            std::size_t key_index = 0;
            int direction = decode ? -1 : 1;
            for (char& c : input) {
                if (std::isupper(static_cast<unsigned char>(c))) {
                    int shift = std::tolower(static_cast<unsigned char>(key[key_index % key.size()])) - 'a';
                    c = static_cast<char>('A' + (c - 'A' + direction * shift + 26) % 26);
                    ++key_index;
                } else if (std::islower(static_cast<unsigned char>(c))) {
                    int shift = std::tolower(static_cast<unsigned char>(key[key_index % key.size()])) - 'a';
                    c = static_cast<char>('a' + (c - 'a' + direction * shift + 26) % 26);
                    ++key_index;
                }
            }
            return input;
        }
};
