#pragma once
#include "Operation.h"
#include <cctype>
#include <regex>

class XOR : public Operation {
    public:
        std::string get_category() const override {
            return "Ciphers";
        }

        std::string get_name() const override {
            return "XOR";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Key", std::string("")},
                {"Key format", std::string("Hex")},
                {"Scheme", std::string("Standard")},
                {"Null preserving", false}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;

    private:
        static std::vector<unsigned char> convert_key(const std::string& key, const std::string& format) {
            std::vector<unsigned char> bytes;

            if (format == "UTF8" || format == "Latin1") {
                bytes.assign(key.begin(), key.end());
            } else if (format == "Hex") {
                std::string digits;
                for (char c : key) {
                    if (std::isxdigit(static_cast<unsigned char>(c))) {
                        digits += c;
                    } else {
                        append_hex_bytes(digits, bytes);
                        digits.clear();
                    }
                }
                append_hex_bytes(digits, bytes);
            } else if (format == "Decimal") {
                static const std::regex decimal(R"(-?\d+)");
                for (std::sregex_iterator it(key.begin(), key.end(), decimal), end; it != end; ++it) {
                    bytes.push_back(static_cast<unsigned char>(std::stoi(it->str())));
                }
            } else if (format == "Binary") {
                std::string bits;
                for (char c : key) {
                    if (c == '0' || c == '1') {
                        bits += c;
                    }
                }
                for (std::size_t i = 0; i < bits.size(); i += 8) {
                    std::string byte = bits.substr(i, 8);
                    bytes.push_back(static_cast<unsigned char>(std::stoul(byte, nullptr, 2)));
                }
            } else if (format == "Base64") {
                static const std::string alphabet =
                    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
                unsigned int value = 0;
                int bits = -8;
                for (char c : key) {
                    std::size_t index = alphabet.find(c);
                    if (index == std::string::npos) {
                        continue;
                    }
                    value = (value << 6) | static_cast<unsigned int>(index);
                    bits += 6;
                    if (bits >= 0) {
                        bytes.push_back(static_cast<unsigned char>((value >> bits) & 0xFF));
                        bits -= 8;
                    }
                }
            } else {
                throw std::invalid_argument("Unsupported XOR key format: " + format);
            }
            return bytes;
        }

        static void append_hex_bytes(const std::string& digits, std::vector<unsigned char>& bytes) {
            for (std::size_t i = 0; i < digits.size(); i += 2) {
                std::string byte = digits.substr(i, 2);
                bytes.push_back(static_cast<unsigned char>(std::stoul(byte, nullptr, 16)));
            }
        }
};
