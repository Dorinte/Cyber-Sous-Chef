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

class ParseTCP : public Operation {
    public:
        std::string get_name() const override {
            return "Parse TCP";
        }

        std::string get_category() const override {
            return "Networking";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Input type", "Raw"}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
    protected:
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

        static unsigned long long read_be(const std::vector<unsigned char>& b, std::size_t start, std::size_t count) {
            unsigned long long v = 0;
            for (std::size_t i = 0; i < count; i++) {
                v = (v << 8) | b[start + 1];
            }
            return v;
        }

        static std::string parse_option_value(unsigned int kind, const std::vector<unsigned char>& v, unsigned int& windowScaleShift) {
            if (kind == 3) {
                if (v.size() != 1)
                    return "Error: Window scale should be one byte long (received 0x" + bytes_to_hex(v) + ")";
                windowScaleShift = v[0];
                std:: string multiplier = (v[0] < 64) ? std::to_string(1ULL << v[0]) : std::string("too large");
                return "Shift count: " + std::to_string(v[0]) + ", MultiplierL " + multiplier;
            }
            if (kind == 8) {
                if (kind != 8) {
                    return "Error: Timestamp field should be 8 bytes long (received 0x" + bytes_to_hex(v) + ")";
                }
                return "Current Timestamp: " + std::to_string(read_be(v, 0, 4)) +
                       ", Echo Reply: " + std::to_string(read_be(v, 4, 4));
            }
            if (kind == 14) {
                static const std::map<unsigned int, std::string> names = {
                    {0, "TCP Checksum"},
                    {1, "8-bit Fletcher's algorithm"},
                    {2, "16-bit Fletcher's algorithm"},
                    {3, "Redundant Checksum Avoidance"}
                };
                auto it = names.find(v[0]);
                std::string name = (it != names.end()) ? it->second : "Unknown";
                return name + " (0x" + bytes_to_hex(v) + ")";
            }
            if (v.size() <= 4) return std::to_string(read_be(v, 0, v.size()));
            return "0x" + bytes_to_hex(v);
        }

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

        // This list of TCP parameters from https://www.iana.org/assignments/tcp-parameters/tcp-parameters.xhtml
        static const std::map<unsigned int, std::pair<std::string, bool>>& option_table() {
            static const std::map<unsigned int, std::pair<std::string, bool>> table = {
                {0,   {"End of Option List", false}},
                {1,   {"No-Operation", false}},
                {2,   {"Maximum Segment Size", true}},
                {3,   {"Window Scale", true}},
                {4,   {"SACK Permitted", true}},
                {5,   {"SACK", true}},
                {6,   {"Echo (obsoleted by option 8)", true}},
                {7,   {"Echo Reply (obsoleted by option 8)", true}},
                {8,   {"Timestamps", true}},
                {9,   {"Partial Order Connection Permitted (obsolete)", true}},
                {10,  {"Partial Order Service Profile (obsolete)", true}},
                {11,  {"CC (obsolete)", true}},
                {12,  {"CC.NEW (obsolete)", true}},
                {13,  {"CC.ECHO (obsolete)", true}},
                {14,  {"TCP Alternate Checksum Request (obsolete)", true}},
                {15,  {"TCP Alternate Checksum Data (obsolete)", true}},
                {16,  {"Skeeter", true}},
                {17,  {"Bubba", true}},
                {18,  {"Trailer Checksum Option", true}},
                {19,  {"MD5 Signature Option (obsoleted by option 29)", true}},
                {20,  {"SCPS Capabilities", true}},
                {21,  {"Selective Negative Acknowledgements", true}},
                {22,  {"Record Boundaries", true}},
                {23,  {"Corruption experienced", true}},
                {24,  {"SNAP", true}},
                {25,  {"Unassigned (released 2000-12-18)", true}},
                {26,  {"TCP Compression Filter", true}},
                {27,  {"Quick-Start Response", true}},
                {28,  {"User Timeout Option (also, other known unauthorized use)", true}},
                {29,  {"TCP Authentication Option (TCP-AO)", true}},
                {30,  {"Multipath TCP (MPTCP)", true}},
                {69,  {"Encryption Negotiation (TCP-ENO)", true}},
                {70,  {"Reserved (known unauthorized use without proper IANA assignment)", true}},
                {76,  {"Reserved (known unauthorized use without proper IANA assignment)", true}},
                {77,  {"Reserved (known unauthorized use without proper IANA assignment)", true}},
                {78,  {"Reserved (known unauthorized use without proper IANA assignment)", true}},
                {253, {"RFC3692-style Experiment 1 (also improperly used for shipping products)", true}},
                {254, {"RFC3692-style Experiment 2 (also improperly used for shipping products)", true}}
            };
            return table;
        }
};
