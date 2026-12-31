#include "Median.h"
#include "StatisticsHelper.h"

std::string Median::transform(std::string input, std::vector<OptionValue> values) {
            std::string delimiter = get_option_value<std::string>("Delimiter", values);
            auto numbers = StatisticsHelper::get_decimal_numbers(input, delimiter);
            if (!numbers) {
                return "NaN";
            }

            std::sort(numbers->begin(), numbers->end());
            std::size_t middle = numbers->size() / 2;
            double median = numbers->size() % 2
                ? (*numbers)[middle]
                : ((*numbers)[middle - 1] + (*numbers)[middle]) / 2.0;
            return StatisticsHelper::format_number(median);
        }
