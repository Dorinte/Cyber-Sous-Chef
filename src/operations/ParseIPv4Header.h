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

class ParseIPv4Header : public Operation {
    public:
        std::string get_name() const override {
            return "Parse IPv4 header";
        }

        std::string get_category() const override {
            return "Networking";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Input type", std::string("Hex")},
                {"Output type", std::string("Table")}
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
                } else {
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

        static std::string hex_num(unsigned int value, int pad) {
            char buf[16];
            std::snprintf(buf, sizeof(buf), "%0*x", pad, value);
            return buf;
        }

        static std::string ipv4_to_str(const std::vector<unsigned char>& b, std::size_t i) {
            return std::to_string(b[i]) + "." + std::to_string(b[i + 1]) + "." + std::to_string(b[i + 2]) + "." + std::to_string(b[i + 3]);
        }

        static const std::map<unsigned int, std::pair<std::string, std::string>>& protocol_table() {
            static const std::map<unsigned int, std::pair<std::string, std::string>> table = {
                {1,   {"ICMP",   "Internet Control Message"}},
                {2,   {"IGMP",   "Internet Group Management"}},
                {6,   {"TCP",    "Transmission Control"}},
                {17,  {"UDP",    "User Datagram"}},
                {41,  {"IPv6",   "IPv6 encapsulation"}},
                {47,  {"GRE",    "Generic Routing Encapsulation"}},
                {50,  {"ESP",    "Encap Security Payload"}},
                {51,  {"AH",     "Authentication Header"}},
                {58,  {"IPv6-ICMP", "ICMP for IPv6"}},
                {89,  {"OSPFIGP","OSPFIGP"}},
                {132, {"SCTP",   "Stream Control Transmission Protocol"}}
            };
            return table;
        }
};
