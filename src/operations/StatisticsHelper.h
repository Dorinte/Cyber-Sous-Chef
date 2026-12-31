#pragma once
#include "Operation.h"
#include <cmath>
#include <cstdlib>
#include <iomanip>

class StatisticsHelper {
    public:
        static std::optional<std::vector<double>> get_decimal_numbers(
            const std::string& input, const std::string& delimiter) {
            static const std::map<std::string, std::string> delimiter_map = {
                {"Line feed", "\n"},
                {"Space", " "},
                {"Comma", ","},
                {"Semi-colon", ";"},
                {"Colon", ":"},
                {"CRLF", "\r\n"}
            };

            auto it = delimiter_map.find(delimiter);
            if (it == delimiter_map.end()) {
                throw std::invalid_argument("Unsupported arithmetic delimiter: " + delimiter);
            }

            std::vector<double> numbers;
            std::size_t start = 0;
            while (start <= input.size()) {
                std::size_t end = input.find(it->second, start);
                std::string item = input.substr(
                    start, end == std::string::npos ? std::string::npos : end - start);
                std::size_t first = item.find_first_not_of(" \t\r\n");
                if (first != std::string::npos) {
                    item = item.substr(first, item.find_last_not_of(" \t\r\n") - first + 1);
                } else {
                    item.clear();
                }
                if (!item.empty()) {
                    char* parse_end = nullptr;
                    double number = std::strtod(item.c_str(), &parse_end);
                    if (parse_end != item.c_str() && parse_end == item.c_str() + item.size() &&
                        std::isfinite(number)) {
                        numbers.push_back(number);
                    }
                }

                if (end == std::string::npos) {
                    break;
                }
                start = end + it->second.size();
            }

            if (numbers.empty()) {
                return std::nullopt;
            }
            return numbers;
        }

        static std::string format_number(double number) {
            if (std::fabs(number) < 1e-12) {
                number = 0.0;
            }
            std::ostringstream output;
            output << std::setprecision(15) << number;
            return output.str();
        }
};
