#include "Subtract.h"
#include <string>

std::string Subtract::transform(std::string input, std::vector<OptionValue> values) {
    auto numbers = get_numbers(input, values);
    if (!numbers) {
        return "NaN";
    }

    int difference = 0;
    for (int num : *numbers) {
        difference -= num;
    }
    return std::to_string(difference);
}
