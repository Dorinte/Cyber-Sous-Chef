#include "ParseIPv4Header.h"

std::string ParseIPv4Header::transform(std::string input, std::vector<OptionValue> values) {
        std::string inputType = get_option_value<std::string>("Input type", values);
        std::string outputType = get_option_value<std::string>("Output type", values);
        
        std::vector<unsigned char> in;
        if (inputType == "Hex") {
            in = hex_to_bytes(input);
        }
        else if (inputType == "Raw") {
            in.assign(input.begin(), input.end());
        }
        else{
            throw std::runtime_error("Unrecognized input type");
        }

        if (in.size() < 20) {
            return "Error: IPv4 header too short.";
        }

        unsigned int version = (in[0] >> 4) & 0x0F;
        unsigned int ihl     = in[0] & 0x0F;
        unsigned int dscp    = (in[1] >> 2) & 0x3F;
        unsigned int ecn     = in[1] & 0x03;
        unsigned int length  = (in[2] << 8) | in[3];
        unsigned int identification = (in[4] << 8) | in[5];
        unsigned int flags   = (in[6] >> 5) & 0x07;
        unsigned int fragOffset = ((in[6] & 0x1F) << 8) | in[7];
        unsigned int ttl      = in[8];
        unsigned int protocol = in[9];
        unsigned int checksum = (in[10] << 8) | in[11];

        std::string version_str = std::to_string(version);
        if (version != 4) {
            version_str += " (Error: for IPv4 headers, this should always be set to 4)";
        }

        std::string ihl_str = std::to_string(ihl);
        std::vector<unsigned char> options;
        if (ihl < 5) {
            ihl_str += " (Error: this should always be at least 5)";
        }
        else if(ihl > 5) {
            std::size_t end = std::min<std::size_t>(ihl * 4, in.size());
            options.assign(in.begin() + 20, in.begin() + end);
        }

        //Protocol Lookup
        auto pit = protocol_table().find(protocol);
        std::string protoKeyword, protoName;
        if (pit != protocol_table().end()) {
            protoKeyword = pit->second.first;
            protoName = pit->second.second;
        }

        //Header Checksum
        std::vector<unsigned char> hdr(in.begin(), in.begin() + 20);
        hdr[10] = 0;
        hdr[11] = 0;
        unsigned int sum = 0;
        for (std::size_t i = 0; i < 20; i += 2) {
            sum += (hdr[i] << 8 | hdr[i + 1]);
        }
        while (sum >> 16) sum = (sum & 0xFFFF) + (sum >> 16);
        unsigned int correct = (~sum) & 0xFFFF;

        std::string checksumResult = hex_num(checksum, 4);
        if (checksum == correct) {
            checksumResult += " (correct)";
        }
        else {
            checksumResult += " (Incorrect, should be " + hex_num(correct, 4) + ")";
        }
        
        std::size_t headerLen = static_cast<std::size_t>(ihl) * 4;
        std::vector<unsigned char> data;
        if (headerLen < in.size()) {
            data.assign(in.begin() + headerLen, in.end());
        }

        if (outputType == "Table") {
            const std::size_t labelWidth = 41;   

            auto row = [&](const std::string& label, const std::string& value) {
                std::string line = label;
                if (line.size() < labelWidth) line.append(labelWidth - line.size(), ' ');
                return line + " : " + value + "\n";
            };
            // Indented detail under a row
            auto sub = [&](const std::string& text) {
                return std::string(labelWidth + 3, ' ') + text + "\n";
            };

            long long dataLen = static_cast<long long>(length) - static_cast<long long>(headerLen);

            std::string out;
            out += row("Version", version_str);
            out += row("Internet Header Length (IHL)", ihl_str + " (" + std::to_string(headerLen) + " bytes)");
            out += row("Differentiated Services Code Point (DSCP)", std::to_string(dscp));
            out += row("Explicit Congestion Notification (ECN)", std::to_string(ecn));
            out += row("Total length", std::to_string(length) + " bytes");
            out += sub("IP header: " + std::to_string(headerLen) + " bytes");
            out += sub("Data: " + std::to_string(dataLen) + " bytes");
            out += row("Identification", "0x" + hex_num(identification, 2) + " (" + std::to_string(identification) + ")");
            out += row("Flags", "0x" + hex_num(flags, 2));
            out += sub("Reserved bit: " + std::to_string(flags >> 2) + " (must be 0)");
            out += sub("Don't fragment: " + std::to_string((flags >> 1) & 1));
            out += sub("More fragments: " + std::to_string(flags & 1));
            out += row("Fragment offset", std::to_string(fragOffset));
            out += row("Time-To-Live", std::to_string(ttl));
            out += row("Protocol", std::to_string(protocol) + ", " + protoName + " (" + protoKeyword + ")");
            out += row("Header checksum", checksumResult);
            out += row("Source IP address", ipv4_to_str(in, 12));
            out += row("Destination IP address", ipv4_to_str(in, 16));
            if (ihl > 5) {
                out += row("Options", bytes_to_hex(options, " "));
            }
            out += row("Data (hex)", bytes_to_hex(data, " "));

            if (!out.empty()) out.pop_back();   
            return out;
        }
        else if (outputType == "Data (hex)") {
            return bytes_to_hex(data, " ");
        } else if (outputType == "Data (raw)") {
            return std::string(data.begin(), data.end());
        }
        throw std::runtime_error("Invalid output type selected.");
}
