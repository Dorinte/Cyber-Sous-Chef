#include "Mode.h"
#include "StatisticsHelper.h"

std::string Mode::transform(std::string input, std::vector<OptionValue> values) {
            std::string delimiter = get_option_value<std::string>("Delimiter", values);
            auto numbers = StatisticsHelper::get_decimal_numbers(input, delimiter);
            if (!numbers) {
                return "NaN";
            }

            std::map<double, std::size_t> counts;
            for (double number : *numbers) {
                ++counts[number];
            }

            std::size_t maximum = 0;
            for (const auto& item : counts) {
                if (item.second > maximum) {
                    maximum = item.second;
                }
            }

            std::string output;
            for (const auto& item : counts) {
                if (item.second == maximum) {
                    if (!output.empty()) {
                        output += "\n";
                    }
                    output += StatisticsHelper::format_number(item.first);
                }
            }
            return output;
        }
