#include "Sum.h"
#include <string>

std::string Sum::transform(std::string input, std::vector<OptionValue> values) {
    auto numbers = get_numbers(input, values);
    if (!numbers) {
        return "NaN";
    }

    int sum = 0;
    for (int num : *numbers) {
        sum += num;
    }
    return std::to_string(sum);
}
