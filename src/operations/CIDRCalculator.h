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

class CIDRCalculator : public Operation {
    public:
        std::string get_name() const override {
            return "CIDR Calculator";
        }

        std::string get_category() const override {
            return "Networking";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Netmask format", std::string("Decimal")}
            };
        }

        //Input is an ipv4 address in CIDR notation e.g. 192.168.1.10/24
        std::string transform(std::string input, std::vector<OptionValue> values) override;
    protected:
        //Parses "x.x.x.x/n". Returns false if bad input
        static bool parse_cidr(const std::string& text, uint32_t& ip, int& prefix);

        //translates dotted binary CIDR
        static std::string ip_to_bin(uint32_t ip) {
            std::string out;
            for (int octet = 3; octet >= 0; octet--) {
                if (octet < 3) out += ".";
                for (int bit = 7; bit >= 0; bit--) {
                    out += ((ip >> (octet * 8 + bit)) & 1) ? '1' : '0';
                }
            }
            return out;
        }

        static std::string ip_to_str(uint32_t ip) {
            return std::to_string((ip >> 24) & 0xFF) + "." + std::to_string((ip >> 16) & 0xFF) + "." +
                   std::to_string((ip >> 8) & 0xFF) + "." + std::to_string(ip & 0xFF);
        }
};
