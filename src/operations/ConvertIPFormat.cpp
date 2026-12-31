#include "ConvertIPFormat.h"
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

std::string ConvertIPFormat::transform(std::string input, std::vector<OptionValue> values) {
    std::string InputFormat = get_option_value<std::string>("Input format", values);
    std::string OutputFormat = get_option_value<std::string>("Output format", values);

    if(InputFormat == OutputFormat) {
        return input;
    }

    uint32_t intermediate = 0;

    //This whole section converts every input format type to decimal for easy conversions
    if (InputFormat == "Dotted Decimal") {
        uint32_t a = 0, b = 0, c = 0, d = 0;
        char dot;
        std::stringstream ss(input);
        ss >> a >> dot >> b >> dot >> c >> dot >> d;
        intermediate = (a * (std::pow(256, 3))) + (b * (std::pow(256, 2))) + (c * (std::pow(256, 1))) + (d * (std::pow(256, 0)));
        if (OutputFormat == "Decimal") {
            return std::to_string(intermediate);
        }
    }
    else if (InputFormat == "Decimal") {
        intermediate = std::stoi(input);
    }
    else if (InputFormat == "Octal") {
        std::vector<uint32_t> octets;
        for (size_t i = 0; i < input.length(); i += 4) {
            std::string byteStr = input.substr(i, 4);
            octets.push_back(std::stoul(byteStr, nullptr, 8));
        }
        while (octets.size() < 4) {
            octets.push_back(0);
        }
        intermediate = (octets[0] << 24) | (octets[1] << 16) | (octets[2] << 8) | octets[3];
    }
    else if (InputFormat == "Hex") {
        if (input.rfind("0x", 0) == 0 || input.rfind("0X", 0) == 0) {
            input = input.substr(2);
        }

        std::vector<uint32_t> octets;
        for (size_t i = 0; i < input.length(); i += 2) {
            std::string byteStr = input.substr(i, 2);
            octets.push_back(std::stoul(byteStr, nullptr, 16));
        }

        while (octets.size() < 4) {
            octets.push_back(0);
        }

        intermediate = (octets[0] << 24) | (octets[1] << 16) | (octets[2] << 8) | octets[3];

        if (OutputFormat == "Decimal") {
            return std::to_string(intermediate);
        }
    }

    //This is all of the output format logic stuff
    uint32_t b1 = (intermediate >> 24) & 0xFF;
    uint32_t b2 = (intermediate >> 16) & 0xFF;
    uint32_t b3 = (intermediate >> 8) & 0xFF;
    uint32_t b4 = intermediate & 0xFF;

    if (OutputFormat == "Dotted Decimal") {
        return std::to_string(b1) + "." +
        std::to_string(b2) + "." +
        std::to_string(b3) + "." +
        std::to_string(b4);
    }
    else if (OutputFormat == "Hex") {
        std::stringstream ss;
        ss << std::hex << std::setfill('0')
        << std::setw(2) << b1
        << std::setw(2) << b2
        << std::setw(2) << b3
        << std::setw(2) << b4;
        return ss.str();
    }
    else if (OutputFormat == "Octal") {
        std::stringstream ss;
        ss << std::oct << std::setfill('0')
        << std::setw(4) << b1
        << std::setw(4) << b2
        << std::setw(4) << b3
        << std::setw(4) << b4;
        return ss.str();
    }
    return "";
}
