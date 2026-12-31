#include "StandardDeviation.h"
#include "StatisticsHelper.h"
#include <cmath>

std::string StandardDeviation::transform(std::string input, std::vector<OptionValue> values) {
            std::string delimiter = get_option_value<std::string>("Delimiter", values);
            auto numbers = StatisticsHelper::get_decimal_numbers(input, delimiter);
            if (!numbers) {
                return "NaN";
            }

            double mean = 0.0;
            for (double number : *numbers) {
                mean += number;
            }
            mean /= numbers->size();

            double sum = 0.0;
            for (double number : *numbers) {
                sum += (number - mean) * (number - mean);
            }

            return StatisticsHelper::format_number(std::sqrt(sum / numbers->size()));
        }
