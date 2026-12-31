#include "Mean.h"
#include "StatisticsHelper.h"

std::string Mean::transform(std::string input, std::vector<OptionValue> values) {
            std::string delimiter = get_option_value<std::string>("Delimiter", values);
            auto numbers = StatisticsHelper::get_decimal_numbers(input, delimiter);
            if (!numbers) {
                return "NaN";
            }

            double sum = 0.0;
            for (double number : *numbers) {
                sum += number;
            }
            return StatisticsHelper::format_number(sum / numbers->size());
        }
