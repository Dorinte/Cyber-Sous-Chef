#include "Wrap.h"
#include <string>

std::string Wrap::transform(std::string input, std::vector<OptionValue> values) {
    int position = get_option_value<int>("Line Width", values);
    if (position <= 0 | position > input.length()) {
        return input;
    }

    std::string result;
    result.reserve(input.size() + input.size() / position);

    for (size_t i = 0; i < input.length(); i++) {
        if (i > 0 && i % position == 0) {
            result += "\n";
        }
        result += input[i];
    }
    return "\n" + result;
}
