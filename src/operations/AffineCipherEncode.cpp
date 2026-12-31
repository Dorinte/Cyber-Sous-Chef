#include "AffineCipherEncode.h"

std::string AffineCipherEncode::transform(std::string input, std::vector<OptionValue> values) {
            int a = get_option_value<int>("a", values);
            int b = get_option_value<int>("b", values);
            return transform_affine(input, a, b, false);
        }
