#include "ExtractEmailAddresses.h"
#include <cctype>
#include <regex>
#include <set>

std::string ExtractEmailAddresses::transform(std::string input, std::vector<OptionValue> values) {
            bool display_total = get_option_value<bool>("Display total", values);
            bool sort = get_option_value<bool>("Sort", values);
            bool unique = get_option_value<bool>("Unique", values);
            static const std::regex email(
                R"(([A-Za-z0-9.!#$%&'*+/=?^_`{|}~-]+@[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?(?:\.[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?)+))");

            std::vector<std::string> results;
            std::set<std::string> seen;
            for (std::sregex_iterator it(input.begin(), input.end(), email), end; it != end; ++it) {
                std::string address = it->str();
                if (!unique || seen.insert(address).second) {
                    results.push_back(address);
                }
            }

            if (sort) {
                std::stable_sort(results.begin(), results.end(), [](const std::string& left, const std::string& right) {
                    std::string left_lower = left;
                    std::string right_lower = right;
                    std::transform(left_lower.begin(), left_lower.end(), left_lower.begin(), [](unsigned char c) {
                        return static_cast<char>(std::tolower(c));
                    });
                    std::transform(right_lower.begin(), right_lower.end(), right_lower.begin(), [](unsigned char c) {
                        return static_cast<char>(std::tolower(c));
                    });
                    return left_lower < right_lower;
                });
            }

            std::ostringstream output;
            if (display_total) {
                output << "Total found: " << results.size() << "\n\n";
            }
            for (std::size_t i = 0; i < results.size(); i++) {
                if (i > 0) {
                    output << "\n";
                }
                output << results[i];
            }
            return output.str();
        }
