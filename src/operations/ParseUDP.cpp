#include "ParseUDP.h"

std::string ParseUDP::transform(std::string input, std::vector<OptionValue> values) {
        std::string inputType = get_option_value<std::string>("Input type", values);

        std::vector<unsigned char> in;
        if (inputType == "Hex") {
            in = hex_to_bytes(input);
        }
        else if (inputType == "Raw") {
            in.assign(input.begin(), input.end());
        }
        else {
            throw std::runtime_error("Unrecognized input type.");
        }

        if (in.size() < 8) {
            return "Error: Need 8 bytes for a UDP header.";
        }

        unsigned int srcPort = (in[0] << 8) | in[1];
        unsigned int dstPort = (in[2] << 8) | in[3];
        unsigned int length  = (in[4] << 8) | in[5];
        std::string checksum = "0x" + bytes_to_hex(std::vector<unsigned char>(in.begin() + 6, in.begin() + 8));

        std::vector<unsigned char> data;
        if (in.size() > 8 && length > 8) {
            std::size_t n = std::min<std::size_t>(length - 8, in.size() - 8);
            data.assign(in.begin() + 8, in.begin() + 8 + n);
        }

        const std::size_t labelWidth = 16;

        auto row = [&](const std::string& label, const std::string& value) {
            std::string line = label;
            if (line.size() < labelWidth) line.append(labelWidth - line.size(), ' ');
            return line + " : " + value + "\n";
        };

        std::string out;
        out += row("Source port", std::to_string(srcPort));
        out += row("Destination port", std::to_string(dstPort));
        out += row("Length", std::to_string(length));
        out += row("Checksum", checksum);
        if (!data.empty()) {
            out += row("Data", "0x" + bytes_to_hex(data));
        }

        if (!out.empty()) out.pop_back();   // drop the final newline
        return out;
}
