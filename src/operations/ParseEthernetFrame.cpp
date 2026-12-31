#include "ParseEthernetFrame.h"

std::string ParseEthernetFrame::transform(std::string input, std::vector<OptionValue> values) {
        std::string inputType = get_option_value<std::string>("Input type", values);
        std::string outputFormat = get_option_value<std::string>("Output type", values);

        std::vector<unsigned char> data;
        if (inputType == "Hex") {
            data = hex_to_bytes(input);
        }
        else if (inputType == "Raw") {
            data.assign(input.begin(), input.end());
        }
        else {
            throw std::runtime_error("Invalid input type selected.");
        }

        //Checks if ethernet header is at least 12 bytes (at least 2 MAC addresses long)
        if (data.size() < 12) {
            return "Error: frame too short";
        }

        std::vector<unsigned char> destinationMac(data.begin(), data.begin() + 6);
        std::vector<unsigned char> sourceMac(data.begin() + 6, data.begin() + 12);

        std::size_t offset = 12;
        std::vector<int> vlans;

        while (offset + 2 <= data.size()) {
            unsigned char t0 = data[offset];
            unsigned char t1 = data[offset + 1];
            offset += 2;

            if ((t0 == 0x81 && t1 == 0x00) || (t0 == 0x88 && t1 == 0xA8)) {
                if (offset + 2 > data.size()) break;
                vlans.push_back(((data[offset] & 0x0F) << 8) | data[offset + 1]);
                offset += 2;
            }
            else {
                break;
            }
        }

        std::vector<unsigned char> packetData(data.begin() + offset, data.end());

        if (outputFormat == "Packet data") {
            return std::string(packetData.begin(), packetData.end());
        }
        else if (outputFormat == "Packet data (hex)") {
            return bytes_to_hex(packetData, " ");
        }
        else if (outputFormat == "Text output") {
            std::string result = "Source MAC: " + bytes_to_hex(sourceMac, ":") +
                                 "\nDestination MAC: " + bytes_to_hex(destinationMac, ":") + "\n";
            if (!vlans.empty()) {
                result += "VLAN: ";
                for (std::size_t i = 0; i < vlans.size(); i++) {
                    if (i > 0) result += ", ";
                    result += std::to_string(vlans[i]);
                }
                result += "\n";
            }
            result += "Data:\n" + bytes_to_hex(packetData, " ");
            return result;
        }
        throw std::runtime_error("Invalid output format selected.");
}
