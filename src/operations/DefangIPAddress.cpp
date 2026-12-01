#include "DefangIPAddress.h"
#include <string>

std::string DefangIPAddress::transform(std::string input, std::vector<OptionValue> values) {
    size_t pos = 0;
    while ((pos = input.find('.', pos)) != std::string::npos) {
        input.replace(pos, 1, "[.]");
        pos += 3;
    }

    pos = 0;
    while ((pos = input.find(':', pos)) != std::string::npos) {
        input.replace(pos, 1, "[:]");
        pos += 3;
    }

    return input;
}
