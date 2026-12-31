#pragma once
#include "Operation.h"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <map>
#include <random>
#include <regex>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class ParseEthernetFrame : public Operation {
    public:
        std::string get_name() const override {
            return "Parse Ethernet Frame";
        }

        std::string get_category() const override {
            return "Networking";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Input type", std::string("Hex")},
                {"Output type", std::string("Text output")}
            };
        }
        
        std::string transform(std::string input, std::vector<OptionValue> values) override;
       
    protected:
        static std::vector<unsigned char> hex_to_bytes(const std::string& input) {
            std::vector<unsigned char> bytes;
            int high = -1;
            for (unsigned char c : input) {
                int v;
                if (c >= '0' && c <= '9')      v = c - '0';
                else if (c >= 'a' && c <= 'f') v = c - 'a' + 10;
                else if (c >= 'A' && c <= 'F') v = c - 'A' + 10;
                else continue;

                if (high < 0) {
                    high = v;
                }
                else{
                    bytes.push_back(static_cast<unsigned char>(high * 16 + v));
                    high = -1;
                }
            }
            return bytes;
        }

        static std::string bytes_to_hex(const std::vector<unsigned char>& bytes, const std::string& sep = ""){
            std::string out;
            char buf[3];
            for (std::size_t i = 0; i < bytes.size(); i++) {
                if (i > 0) out += sep;
                std::snprintf(buf, sizeof(buf), "%02x", bytes[i]);
                out += buf;
            }
            return out;
        }
};
