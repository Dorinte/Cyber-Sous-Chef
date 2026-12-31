#pragma once
#include "Operation.h"
#include <cctype>
#include <numeric>

class AffineCipher : public Operation {
    protected:
        std::string transform_affine(std::string input, int a, int b, bool decode) {
            if (a < 0 || b < 0) {
                throw std::invalid_argument("The values of a and b can only be non-negative integers");
            }
            if (std::gcd(a, 26) != 1) {
                throw std::invalid_argument("The value of a must be coprime to 26");
            }

            a %= 26;
            b %= 26;
            int inverse = 0;
            for (int i = 0; i < 26; i++) {
                if ((a * i) % 26 == 1) {
                    inverse = i;
                    break;
                }
            }

            for (char& c : input) {
                bool uppercase = std::isupper(static_cast<unsigned char>(c)) != 0;
                bool lowercase = std::islower(static_cast<unsigned char>(c)) != 0;
                if (!uppercase && !lowercase) {
                    continue;
                }

                char first = uppercase ? 'A' : 'a';
                int value = c - first;
                int result = decode
                    ? inverse * ((value - b + 26) % 26)
                    : a * value + b;
                c = static_cast<char>(first + ((result % 26 + 26) % 26));
            }
            return input;
        }
};
