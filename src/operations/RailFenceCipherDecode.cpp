#include "RailFenceCipherDecode.h"

std::string RailFenceCipherDecode::transform(std::string input, std::vector<OptionValue> values) {
            int key = get_option_value<int>("Key", values);
            int offset = get_option_value<int>("Offset", values);
            validate_options(input, key, offset);
            return decode_rail_fence(input, key, offset);
        }
