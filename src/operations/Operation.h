#pragma once
#include <algorithm>
#include <iterator>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

using OptionValue = std::variant<bool, int, std::string>;

class Option {
    public:
        std::string name;
        OptionValue default_value;
};

// BASE CLASS FOR Operations
class Operation {
    public:
        virtual std::vector<Option> get_options() const {
            return std::vector<Option>();
        }

        virtual std::string get_category() const {
            return "Uncategorized";
        }

        // Need output format? image / text
        virtual std::string get_name() const {
            return "Base Operation";
        }

        virtual std::string transform(std::string input, std::vector<OptionValue> values) {
            return "n/a";
        }

    protected:
        template <typename T>
        T   get_option_value(const std::string& key, const std::vector<OptionValue>& values) {
            auto options = get_options();
            auto it = std::find_if(options.begin(), options.end(), [key](const Option& opt) {
                    return opt.name == key;
            });

            if (it == options.end())
                throw std::runtime_error("unknown option \"" + key + "\" for " + get_name());

            const std::size_t index = std::distance(options.begin(), it);
            if (index >= values.size() || !std::holds_alternative<T>(values[index])) {
                throw std::runtime_error("no valid value for \"" + key + "\" for op " + get_name());
            }

            return std::get<T>(values[index]);
        }

        //Retrieves a vector of integers from a string based on chosen delimiter. Used for arithmetic operations below.
        std::optional<std::vector<int>> get_numbers(const std::string& input, const std::vector<OptionValue>& values) {
            static const std::map<std::string, char> delimiter_map = {
                {"New Line", '\n'},
                {"Space", ' '},
                {"Comma", ','},
                {"Semicolon", ';'},
                {"Tab", '\t'}
            };

            std::string delimiter = get_option_value<std::string>("Delimiter", values);
            auto it = delimiter_map.find(delimiter);
            char delim = (it != delimiter_map.end()) ? it->second : '\n';

            std::vector<int> numbers;
            std::stringstream ss(input);
            std::string counter;

            while (std::getline(ss, counter, delim)) {
                if (counter.empty()) continue;

                std::size_t pos = 0;
                try {
                    numbers.push_back(std::stoi(counter, &pos));
                }
                catch (const std::exception&) {
                    return std::nullopt;
                }
                if (pos != counter.size()) return std::nullopt;
            }
            return numbers;
        }
};
