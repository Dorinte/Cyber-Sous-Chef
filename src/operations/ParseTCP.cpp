#include "ParseTCP.h"

std::string ParseTCP::transform(std::string input, std::vector<OptionValue> values) {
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

        if (in.size() < 20) {
            return "Error: Need at least 20 bytes for a TCP header.";
        }

        unsigned long long srcPort = read_be(in, 0, 2);
        unsigned long long dstPort = read_be(in, 2, 2);
        unsigned long long seqNum = read_be(in, 4, 4);
        unsigned long long ackNum = read_be(in, 8, 4);
        unsigned int dataOffset = in[12];
        unsigned int reserved = (in[12] >> 1) & 0x07;
        unsigned int ns = in[12] & 0x01;
        unsigned int flagBits = in[12];
        unsigned long long window = read_be(in, 14, 2);
        std::string checksum = "0x" + bytes_to_hex(std::vector<unsigned char>(in.begin() + 16, in.begin() + 18));
        std::string urgent = "0x" + bytes_to_hex(std::vector<unsigned char>(in.begin() + 18, in.begin() + 20));

        std::size_t pos = 20;
        unsigned int windowScaleShift = 0;
        std::vector<std::string> optionLines;
        bool seenEnd = false, seenNop = false;

        if (dataOffset > 5) {
            long long remaining = static_cast<long long>(dataOffset) * 4 - 20;
            while (remaining > 0 && pos < in.size()) {
                unsigned int kind = in[pos++];

                std::string name = "Reserved";
                bool hasLength = true;
                auto it = option_table().find(kind);
                if (it != option_table().end()) {
                    name = it->second.first;
                    hasLength = it->second.second;
                }

                bool show = true;
                if (kind == 0) {show = !seenEnd; seenEnd = true;}
                if (kind == 1) {show = !seenNop; seenNop = true;}

                std::vector<std::string> lines;
                lines.push_back(name);
                lines.push_back(" Kind: " + std::to_string(kind));

                unsigned int length = 0;
                if (hasLength) {
                    if (pos >= in.size()) {if (show) optionLines.insert(optionLines.end(), lines.begin(), lines.end()); break;}
                    length = in[pos++];
                    lines.push_back(" Length: " + std::to_string(length));

                    if (length > 2) {
                        std::size_t n = length - 2;
                        if (pos + n > in.size()) {
                            lines.push_back(" Value Error: option runs past end of data.");
                            optionLines.insert(optionLines.end(), lines.begin(), lines.end());
                            pos = in.size();
                            break;
                        }
                        std::vector<unsigned char> v(in.begin() + pos, in.begin() + pos + n);
                        pos += n;
                        lines.push_back(" Value: " + parse_option_value(kind, v, windowScaleShift));
                    }
                }
                if (show) optionLines.insert(optionLines.end(), lines.begin(), lines.end());

                remaining -= (length ? length : 1);
            }
        }

        std::vector<unsigned char> data;
        if (pos < in.size()) {
            data.assign(in.begin() + pos, in.end());
        }

        std::string scaled = (windowScaleShift <= 47)
            ? std::to_string(window << windowScaleShift)
            : std::string ("too large");

        //Console output
        const std::size_t labelWidth = 22;   

        auto row = [&](const std::string& label, const std::string& value) {
            std::string line = label;
            if (line.size() < labelWidth) line.append(labelWidth - line.size(), ' ');
            line += " :";
            if (!value.empty()) line += " " + value;
            return line + "\n";
        };
        auto sub = [&](const std::string& text) {
            return std::string(labelWidth + 3, ' ') + text + "\n";
        };

        std::string out;
        out += row("Source port", std::to_string(srcPort));
        out += row("Destination port", std::to_string(dstPort));
        out += row("Sequence number", std::to_string(seqNum));
        out += row("Acknowledgement number", std::to_string(ackNum));
        out += row("Data offset", std::to_string(dataOffset) + " (" + std::to_string(dataOffset * 4) + " bytes)");
        out += row("Flags", "");
        out += sub("Reserved: " + std::string(1, ((reserved >> 2) & 1) ? '1' : '0')
                                + std::string(1, ((reserved >> 1) & 1) ? '1' : '0')
                                + std::string(1, (reserved & 1) ? '1' : '0'));
        out += sub("NS:  " + std::to_string(ns));
        out += sub("CWR: " + std::to_string((flagBits >> 7) & 1));
        out += sub("ECE: " + std::to_string((flagBits >> 6) & 1));
        out += sub("URG: " + std::to_string((flagBits >> 5) & 1));
        out += sub("ACK: " + std::to_string((flagBits >> 4) & 1));
        out += sub("PSH: " + std::to_string((flagBits >> 3) & 1));
        out += sub("RST: " + std::to_string((flagBits >> 2) & 1));
        out += sub("SYN: " + std::to_string((flagBits >> 1) & 1));
        out += sub("FIN: " + std::to_string(flagBits & 1));
        out += row("Window size", std::to_string(window) + " (Scaled: " + scaled + ")");
        out += row("Checksum", checksum);
        out += row("Urgent pointer", urgent);

        if (!optionLines.empty()) {
            out += row("Options", optionLines[0]);
            for (std::size_t i = 1; i < optionLines.size(); i++) {
                out += sub(optionLines[i]);
            }
        }
        if (!data.empty()) {
            out += row("Data", "0x" + bytes_to_hex(data));
        }

        if (!out.empty()) out.pop_back();   
        return out;
}
