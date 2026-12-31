#include "Multiply.h"
#include <string>

std::string Multiply::transform(std::string input, std::vector<OptionValue> values) {
    auto numbers = get_numbers(input, values);
    if (!numbers) {
        return "NaN";
    }

    int product = 1;
    for (int num : *numbers) {
        product *= num;
    }
    return std::to_string(product);
}
