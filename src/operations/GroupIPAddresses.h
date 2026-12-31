#pragma once
#include "Operation.h"
#include <cstdint>

//This ones a bit involved but basically it groups a list of IP addresses into their respective subnets depending on the provided CIDR value.
//It returns the following in order from smallest IP to largest:
//    The bucket under which the values underneath fall under given the size of the subnet and the given CIDR block notation.
//    The IP values in the list which fall under that IP range.
//The tool on CC allows for IPv6 grouping but if you think I'm touching that you're mental
class GroupIPAddresses : public Operation {
    public:
        std::string get_name() const override {
            return "Group IP Addresses";
        }

        std::string get_category() const override {
            return "Networking";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Delimiter", std::string(" ")},
                {"Subnet (CIDR)", 24},
                {"Only show subnets", false}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;

    private:
        static void validate_delimiter(const std::string& delimiter);
        static void validate_CIDR_range(const int& CIDR);
        static uint32_t prefix_to_mask(int prefix);
        static std::vector<std::string> split(const std::string& text, const std::string& delimiter);
        static uint32_t ip_to_uint32(const std::string& ip);
        static std::string uint32_to_ip(uint32_t val);
};
