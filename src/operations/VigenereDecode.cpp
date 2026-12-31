#include "VigenereDecode.h"

std::string VigenereDecode::transform(std::string input, std::vector<OptionValue> values) {
            std::string key = get_option_value<std::string>("Key", values);
            return transform_vigenere(input, key, true);
        }
