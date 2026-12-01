#include "Divide.h"
#include <string>

std::string Divide::transform(std::string input, std::vector<OptionValue> values) {
    auto numbers = get_numbers(input, values);
    if (!numbers || numbers->empty()) {
        //nothing to divide, and numbers[0] would be reading past the end of the vector
        return "NaN";
    }

    float quotient = (*numbers)[0];
    for (std::size_t i = 1; i < numbers->size(); i++) {
        if ((*numbers)[i] == 0) {
            return "NaN";
        }
        quotient /= (*numbers)[i];
    }
    return std::to_string(quotient);
}
