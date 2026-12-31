#include "AtbashCipher.h"

std::string AtbashCipher::transform(std::string input, std::vector<OptionValue> values) {
            for (char& c : input) {
                if (c >= 'a' && c <= 'z') {
                    c = static_cast<char>('a' + 'z' - c);
                } else if (c >= 'A' && c <= 'Z') {
                    c = static_cast<char>('A' + 'Z' - c);
                }
            }
            return input;
        }
