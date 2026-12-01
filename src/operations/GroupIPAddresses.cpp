#include "GroupIPAddresses.h"
#include <algorithm>
#include <cstdint>
#include <map>
#include <sstream>
#include <stdexcept>

std::string GroupIPAddresses::transform(std::string input, std::vector<OptionValue> values) {
    int cidr = get_option_value<int>("Subnet (CIDR)", values);
    std::string delimiter = get_option_value<std::string>("Delimiter", values);
    bool only_show_subnets = get_option_value<bool>("Only show subnets", values);

    validate_delimiter(delimiter);
    validate_CIDR_range(cidr);

    uint32_t mask = prefix_to_mask(cidr);
    std::map<uint32_t, std::vector<uint32_t>> subnets;

    //Splits the string based on delimiter and converts each value to uint32 and adds to map for calculations.
    for (const auto& ip_str : split(input, delimiter)) {
        if (ip_str.empty()) continue;
        uint32_t ip = ip_to_uint32(ip_str);
        subnets[ip & mask].push_back(ip);
    }

    //All the annoying output logic
    std::ostringstream out;
    for(auto& [net_id, members] : subnets) {
        out << uint32_to_ip(net_id) << "/" << cidr << std::endl;

        //The only_show_subnets option prints out only the buckets not the IPs that fall within them (the net_id values).
        if(!only_show_subnets) {
            std::sort(members.begin(), members.end());
            for (uint32_t member : members) {
                out << " " << uint32_to_ip(member) << std::endl;
            }
            out << std::endl;
        }
    }

    return out.str();
}

//Verifies delimiter is one of the allowed ones and yells at you if it doesn't match.
void GroupIPAddresses::validate_delimiter(const std::string& delimiter) {
    if (delimiter != "\n" && delimiter != " " && delimiter != "," && delimiter != ";") {
        throw std::invalid_argument("bad delimiter");
    }
}

void GroupIPAddresses::validate_CIDR_range(const int& CIDR) {
    if (CIDR < 0 || CIDR > 32) {
        throw std::invalid_argument("CIDR value must be between 0 and 32");
    }
}

//Converts CIDR prefix to subnet mask
uint32_t GroupIPAddresses::prefix_to_mask(int prefix) {
    if (prefix <= 0) return 0;
    if (prefix >= 32) return 0xFFFFFFFF;
    return 0xFFFFFFFF << (32 - prefix);
}

//Splits the string removing the delimiter so the values can be worked on
std::vector<std::string> GroupIPAddresses::split(const std::string& text, const std::string& delimiter) {
    std::vector<std::string> point;
    if(delimiter.empty()) {
        std::stringstream ss(text);
        std::string item;
        while (ss >> item) point.push_back(item);
        return point;
    }

    size_t start = 0;
    size_t end = text.find(delimiter);
    while (end != std::string::npos) {
        point.push_back(text.substr(start, end - start));
        start = end + delimiter.length();
        end = text.find(delimiter, start);
    }
    point.push_back(text.substr(start));
    return point;
}

//converting IP string to uint32 so I can do bitwise AND
uint32_t GroupIPAddresses::ip_to_uint32(const std::string& ip) {
    //Octet values
    uint32_t a = 0, b = 0, c = 0, d = 0;
    char dot;
    std::stringstream ss(ip);
    ss >> a >> dot >> b >> dot >> c >> dot >> d;
    return (a << 24) | (b << 16) | (c << 8) | d;
}

//Returning uint32 back to IP string for presentation
std::string GroupIPAddresses::uint32_to_ip(uint32_t val) {
    return std::to_string((val >> 24) & 0xFF) + "." +
           std::to_string((val >> 16) & 0xFF) + "." +
           std::to_string((val >> 8) & 0xFF) + "." +
           std::to_string(val & 0xFF);
}
