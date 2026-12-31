#include "Subtract.h"
#include <string>

std::string Subtract::transform(std::string input, std::vector<OptionValue> values) {
    auto numbers = get_numbers(input, values);
    if (!numbers || numbers->empty()) {
        return "NaN";
    }

    int difference = numbers->front();
    for (std::size_t i = 1; i < numbers->size(); ++i) {
        difference -= (*numbers)[i];
    }
    
    return std::to_string(difference);
}
