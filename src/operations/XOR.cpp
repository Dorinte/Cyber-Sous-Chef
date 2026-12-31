#include "XOR.h"

std::string XOR::transform(std::string input, std::vector<OptionValue> values) {
            std::string key = get_option_value<std::string>("Key", values);
            std::string format = get_option_value<std::string>("Key format", values);
            std::string scheme = get_option_value<std::string>("Scheme", values);
            bool null_preserving = get_option_value<bool>("Null preserving", values);
            std::vector<unsigned char> key_bytes = convert_key(key, format);
            static const std::vector<std::string> schemes = {
                "Standard", "Input differential", "Output differential", "Cascade"
            };
            if (std::find(schemes.begin(), schemes.end(), scheme) == schemes.end()) {
                throw std::invalid_argument("Unsupported XOR scheme: " + scheme);
            }
            if (key_bytes.empty()) {
                key_bytes.push_back(0);
            }

            for (std::size_t i = 0; i < input.size(); i++) {
                unsigned char input_byte = static_cast<unsigned char>(input[i]);
                std::size_t key_index = i % key_bytes.size();
                unsigned char key_byte = scheme == "Cascade"
                    ? (i + 1 < input.size() ? static_cast<unsigned char>(input[i + 1]) : 0)
                    : key_bytes[key_index];
                bool preserve = null_preserving && (input_byte == 0 || input_byte == key_byte);
                unsigned char result = preserve
                    ? input_byte
                    : static_cast<unsigned char>(input_byte ^ key_byte);
                input[i] = static_cast<char>(result);

                if (!preserve && scheme == "Input differential") {
                    key_bytes[key_index] = input_byte;
                } else if (!preserve && scheme == "Output differential") {
                    key_bytes[key_index] = result;
                }
            }
            return input;
        }
        
