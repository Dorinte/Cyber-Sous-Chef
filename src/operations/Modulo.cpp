#include "Modulo.h"
#include <string>

std::string Modulo::transform(std::string input, std::vector<OptionValue> values) {
    auto numbers = get_numbers(input, values);
    if (!numbers) {
        return "NaN";
    }

    int modulussy = get_option_value<int>("Modulus", values);

    if (modulussy == 0) {
        return "NaN";
    }

    std::string output;
    for (std::size_t i = 0; i < numbers->size(); i++) {
        if (i > 0) output += " ";
        output += std::to_string((*numbers)[i] % modulussy);
    }
    return output;
}
