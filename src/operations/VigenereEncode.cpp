#include "VigenereEncode.h"

std::string VigenereEncode::transform(std::string input, std::vector<OptionValue> values) {
            std::string key = get_option_value<std::string>("Key", values);
            return transform_vigenere(input, key, false);
        }
